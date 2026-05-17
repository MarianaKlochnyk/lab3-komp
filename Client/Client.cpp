#include <iostream>
#include <windows.h>
#include <string>

void DiscoverServer() {
    HANDLE hSlot = CreateFile(L"\\\\.\\mailslot\\server_discovery", GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hSlot != INVALID_HANDLE_VALUE) {
        const char* msg = "Привіт, я шукаю сервер!";
        DWORD written;
        WriteFile(hSlot, msg, strlen(msg) + 1, &written, NULL);
        CloseHandle(hSlot);
        std::cout << "Сервер сповіщено через Mailslot.\n";
    }
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    DiscoverServer();

    HANDLE hPipe = CreateFile(L"\\\\.\\pipe\\server_pipe", GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);

    if (hPipe == INVALID_HANDLE_VALUE) {
        std::cerr << "Не вдалося підключитися до каналу.\n";
        return 1;
    }

    std::string message;
    while (true) {
        std::cout << ">> ";
        std::getline(std::cin, message);
        if (message == "exit") break;

        DWORD written;
        WriteFile(hPipe, message.c_str(), message.size() + 1, &written, NULL);
    }

    CloseHandle(hPipe);
    return 0;
}