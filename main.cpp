#include "WinCompat.h"
#include "GameManager.h"
#include <windows.h>
#include <iostream>
#include <random>
#include <string>

// Windows Terminal이면 전체화면에서 다시 시작합니다. 재실행 표식으로 반복을 막습니다.
static bool startFullscreen(int argc, wchar_t** argv)
{
    for (int i = 1; i < argc; ++i) {
        if (std::wstring(argv[i]) == L"--terminal-ready") { return false; }
    }
    wchar_t terminal[32768] = {}, executable[32768] = {};
    DWORD exeSize = GetModuleFileNameW(nullptr, executable, 32768);
    DWORD terminalSize = SearchPathW(nullptr, L"wt.exe", nullptr, 32768, terminal, nullptr);
    if (exeSize > 0 && exeSize < 32768 && terminalSize > 0 && terminalSize < 32768) {
        std::wstring command = L"\"" + std::wstring(terminal) +
            L"\" -w new -F new-tab -- \"" + executable + L"\" --terminal-ready";
        STARTUPINFOW startup = {};
        startup.cb = sizeof(startup);
        PROCESS_INFORMATION process = {};
        if (CreateProcessW(terminal, &command[0], nullptr, nullptr, FALSE, 0,
                           nullptr, nullptr, &startup, &process)) {
            CloseHandle(process.hThread);
            CloseHandle(process.hProcess);
            return true;
        }
    }
    COORD size = {};
    if (!SetConsoleDisplayMode(GetStdHandle(STD_OUTPUT_HANDLE), CONSOLE_FULLSCREEN_MODE, &size)) {
        HWND window = GetConsoleWindow();
        if (window) { ShowWindow(window, SW_MAXIMIZE); }
    }
    return false;
}

int wmain(int argc, wchar_t** argv)
{
    try {
        if (startFullscreen(argc, argv)) { return 0; }
        GameManager game(std::random_device{}(), true);
        game.run();
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
