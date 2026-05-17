#include <iostream>
#include <windows.h>
#include <string>
#include <vector>

DWORD WINAPI ClientHandler(LPVOID lpParam) {
    HANDLE hPipe = (HANDLE)lpParam;
    char buffer[512];
    DWORD bytesRead;

    while (ReadFile(hPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        std::cout << "[Pipe] Отримано: " << buffer << std::endl;
    }

    std::cout << "Клієнт відключився від каналу." << std::endl;
    DisconnectNamedPipe(hPipe);
    CloseHandle(hPipe);
    return 0;
}

DWORD WINAPI MailslotListener(LPVOID lpParam) {
    HANDLE hSlot = CreateMailslot(L"\\\\.\\mailslot\\server_discovery", 0, MAILSLOT_WAIT_FOREVER, NULL);
    if (hSlot == INVALID_HANDLE_VALUE) return 1;

    std::cout << "[Mailslot] Слухаю запити на виявлення...\n";
    char buffer[256];
    DWORD bytesRead;

    while (ReadFile(hSlot, buffer, sizeof(buffer), &bytesRead, NULL)) {
        std::cout << "[Mailslot] Клієнт знайшов сервер! Повідомлення: " << buffer << std::endl;
    }
    return 0;
}

int main() {
    SetConsoleOutputCP(1251);

    CreateThread(NULL, 0, MailslotListener, NULL, 0, NULL);

    std::cout << "Сервер запущено. Очікування Named Pipe підключень...\n";

    while (true) {
        HANDLE hPipe = CreateNamedPipe(
            L"\\\\.\\pipe\\server_pipe",
            PIPE_ACCESS_DUPLEX,
            PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT,
            PIPE_UNLIMITED_INSTANCES, 512, 512, 0, NULL);

        if (ConnectNamedPipe(hPipe, NULL) || GetLastError() == ERROR_PIPE_CONNECTED) {
            std::cout << "Новий клієнт підключився через Pipe!\n";
            CreateThread(NULL, 0, ClientHandler, (LPVOID)hPipe, 0, NULL);
        }
        else {
            CloseHandle(hPipe);
        }
    }
    return 0;
}