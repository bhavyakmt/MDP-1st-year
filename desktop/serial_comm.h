#pragma once
#include <string>

class SerialComm {
public:
    SerialComm();
    ~SerialComm();
    bool openPort(const std::string& portName, unsigned int baudRate);
    void closePort();
    bool isOpen() const;
    bool sendLine(const std::string& line);
    bool readLine(std::string& line);
    const std::string& lastError() const;

private:
    void* handle_;
    std::string pending_;
    std::string lastError_;
};
