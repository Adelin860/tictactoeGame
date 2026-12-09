#include <iostream>
#include "colors.h"

#ifdef _WIN32
#include <windows.h>
#endif

void printSymbol(char symbol)
{
    std::cout.flush();

    if (symbol != 'X' && symbol != 'O')
    {
        std::cout << symbol;
        return;
    }

#ifdef _WIN32
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(console, &info))
    {
        WORD original = info.wAttributes;
        WORD background = original & 0xF0;

        if (symbol == 'X')
            SetConsoleTextAttribute(console, background | FOREGROUND_RED);
        else
            SetConsoleTextAttribute(console, background | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

        std::cout << symbol;
        std::cout.flush();
        SetConsoleTextAttribute(console, original);
        return;
    }
    std::cout << symbol; // output is redirected, no colour
#else
    if (symbol == 'X')
        std::cout << "\033[31m" << symbol << "\033[0m";
    else
        std::cout << "\033[94m" << symbol << "\033[0m";
#endif
}