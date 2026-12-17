#include "serial_comm.h"
#include <windows.h>

SerialComm::SerialComm() : handle_(INVALID_HANDLE_VALUE) {}
SerialComm::~SerialComm() { closePort(); }

bool SerialComm::openPort(const std::string& portName, unsigned int baudRate) {
    closePort();
    std::string path = portName;
    if (path.rfind("\\\\.\\", 0) != 0) path = "\\\\.\\" + path;
    HANDLE h = CreateFileA(path.c_str(), GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                           OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) {
        lastError_ = "Could not open " + portName + " (check COM port and close Serial Monitor).";
        return false;
    }

    DCB dcb{};
    dcb.DCBlength = sizeof(dcb);
    if (!GetCommState(h, &dcb)) {
        lastError_ = "Could not read serial settings.";
        CloseHandle(h);
        return false;
    }
    dcb.BaudRate = baudRate;
    dcb.ByteSize = 8;
    dcb.Parity = NOPARITY;
    dcb.StopBits = ONESTOPBIT;
    dcb.fBinary = TRUE;
    dcb.fDtrControl = DTR_CONTROL_ENABLE;
    if (!SetCommState(h, &dcb)) {
        lastError_ = "Could not configure serial port.";
        CloseHandle(h);
        return false;
    }

    COMMTIMEOUTS timeouts{};
    timeouts.ReadIntervalTimeout = MAXDWORD;
    timeouts.ReadTotalTimeoutConstant = 5;
    timeouts.ReadTotalTimeoutMultiplier = 0;
    timeouts.WriteTotalTimeoutConstant = 50;
    timeouts.WriteTotalTimeoutMultiplier = 0;
    SetCommTimeouts(h, &timeouts);
    PurgeComm(h, PURGE_RXCLEAR | PURGE_TXCLEAR);
    handle_ = h;
    pending_.clear();
    lastError_.clear();
    return true;
}

void SerialComm::closePort() {
    if (isOpen()) CloseHandle(static_cast<HANDLE>(handle_));
    handle_ = INVALID_HANDLE_VALUE;
    pending_.clear();
}

bool SerialComm::isOpen() const { return handle_ != INVALID_HANDLE_VALUE; }

bool SerialComm::sendLine(const std::string& line) {
    if (!isOpen()) return false;
    std::string bytes = line + "\n";
    DWORD written = 0;
    bool ok = WriteFile(static_cast<HANDLE>(handle_), bytes.data(),
                        static_cast<DWORD>(bytes.size()), &written, nullptr) &&
              written == bytes.size();
    if (!ok) lastError_ = "Serial write failed.";
    return ok;
}

bool SerialComm::readLine(std::string& line) {
    if (!isOpen()) return false;
    char buffer[256];
    DWORD count = 0;
    if (ReadFile(static_cast<HANDLE>(handle_), buffer, sizeof(buffer), &count, nullptr) && count) {
        pending_.append(buffer, buffer + count);
    }
    const std::size_t newline = pending_.find('\n');
    if (newline == std::string::npos) return false;
    line = pending_.substr(0, newline);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    pending_.erase(0, newline + 1);
    return true;
}

const std::string& SerialComm::lastError() const { return lastError_; }
