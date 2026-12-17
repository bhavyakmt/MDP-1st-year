#include "raylib.h"
#include "morphx_config.h"
#include "serial_comm.h"
#include <algorithm>
#include <string>

struct ModeButton { const char* label; const char* command; Rectangle bounds; };

int main(int argc, char** argv) {
    const std::string port = argc > 1 ? argv[1] : MORPHX_DEFAULT_COM_PORT;
    InitWindow(MORPHX_GUI_WIDTH, MORPHX_GUI_HEIGHT, "MORPH-X Robot Control");
    SetTargetFPS(60);

    SerialComm serial;
    std::string status = "Disconnected — hardware outputs require confirmed wiring.";
    std::string lastReply = "No robot response yet.";
    bool wasDriving = false;
    double lastDriveSend = 0;
    ModeButton modes[] = {
        {"1  Compact", "COMPACT", {40, 120, 235, 72}},
        {"2  Snake / elongated", "SNAKE", {300, 120, 260, 72}},
        {"3  Wide / stable", "WIDE", {585, 120, 235, 72}},
        {"4  Manipulation", "MANIPULATION", {845, 120, 195, 72}},
    };

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();
            Rectangle connect = {40, 225, 190, 52};
            Rectangle stop = {250, 225, 170, 52};
            if (CheckCollisionPointRec(mouse, connect)) {
                if (serial.isOpen()) {
                    serial.sendLine("STOP");
                    serial.closePort();
                    status = "Disconnected.";
                } else if (serial.openPort(port, MORPHX_DEFAULT_BAUD)) {
                    serial.sendLine("PING");
                    status = "Connected to " + port + ". Hardware commands may be disabled in firmware.";
                } else status = serial.lastError();
            }
            if (CheckCollisionPointRec(mouse, stop)) {
                if (serial.isOpen()) serial.sendLine("STOP");
                wasDriving = false;
                status = "STOP sent.";
            }
            for (const auto& mode : modes) {
                if (CheckCollisionPointRec(mouse, mode.bounds)) {
                    if (serial.isOpen()) {
                        serial.sendLine(std::string("MODE ") + mode.command);
                        serial.sendLine("STOP");
                    }
                    status = std::string("Selected ") + mode.command + " mode.";
                    wasDriving = false;
                }
            }
        }

        int left = 0, right = 0;
        const int p = MORPHX_DRIVE_POWER;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) left = right = p;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) left = right = -p;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) { left = -p; right = p; }
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) { left = p; right = -p; }
        const bool driving = left != 0 || right != 0;
        if (serial.isOpen()) {
            const double now = GetTime();
            if (driving && (now - lastDriveSend > 0.12 || !wasDriving)) {
                serial.sendLine("DRIVE " + std::to_string(left) + " " + std::to_string(right));
                lastDriveSend = now;
            } else if (!driving && wasDriving) {
                serial.sendLine("STOP");
            }
            std::string reply;
            while (serial.readLine(reply)) lastReply = reply;
        }
        wasDriving = driving;

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("MORPH-X", 40, 30, 34, DARKBLUE);
        DrawText("Select a morphology mode", 40, 78, 20, DARKGRAY);
        for (const auto& mode : modes) {
            DrawRectangleRec(mode.bounds, Color{225, 234, 246, 255});
            DrawRectangleLinesEx(mode.bounds, 2, DARKBLUE);
            DrawText(mode.label, (int)mode.bounds.x + 12, (int)mode.bounds.y + 24, 18, BLACK);
        }
        DrawRectangle(40, 225, 190, 52, serial.isOpen() ? MAROON : DARKGREEN);
        DrawText(serial.isOpen() ? "Disconnect" : TextFormat("Connect %s", port.c_str()),
                 54, 241, 18, RAYWHITE);
        DrawRectangle(250, 225, 170, 52, MAROON);
        DrawText("EMERGENCY STOP", 266, 241, 17, RAYWHITE);
        DrawText("Drive: W/A/S/D or arrow keys. Release keys to stop.", 40, 320, 20, BLACK);
        DrawText("Servo angle: not enabled in this first GUI pass.", 40, 355, 18, DARKGRAY);
        DrawText("Camera: run vision/camera_viewer.py separately.", 40, 390, 18, DARKGRAY);
        DrawText(TextFormat("Link: %s", status.c_str()), 40, 470, 18, BLACK);
        DrawText(TextFormat("Robot: %s", lastReply.c_str()), 40, 505, 18, DARKGRAY);
        DrawText("Safe prototype: firmware defaults to HW_CONFIGURED=0; drive and servo outputs are rejected.",
                 40, 590, 16, MAROON);
        EndDrawing();
    }
    if (serial.isOpen()) { serial.sendLine("STOP"); serial.closePort(); }
    CloseWindow();
    return 0;
}
