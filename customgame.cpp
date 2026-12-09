#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include "customgame.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace
{
    const int MIN_SIZE = 3;
    const int MAX_SIZE = 7;
    const int MIN_WIN = 3;

    typedef std::vector<std::vector<char> > Grid;

    struct Settings
    {
        int size;
        int winLength;
    };

    struct Move
    {
        int row;
        int col;
        char symbol;
    };

    // ---------------------------------------------------------------
    // Colours: X = deep red, O = bright blue
    // ---------------------------------------------------------------
    void printSymbol(char symbol)
    {
        std::cout.flush();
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

    // ---------------------------------------------------------------
    // Input helpers
    // ---------------------------------------------------------------

    // Keeps asking until the player enters a number between low and high.
    // Returns -1 if the input stream is closed.
    int readNumber(const std::string &prompt, int low, int high)
    {
        int value;
        while (true)
        {
            std::cout << prompt;
            if (!(std::cin >> value))
            {
                if (std::cin.eof())
                    return -1;
                std::cin.clear();
                std::cin.ignore(1000, '\n');
                std::cout << "Invalid input. Enter a number.\n";
                continue;
            }
            if (value < low || value > high)
            {
                std::cout << "Please enter a number between " << low << " and " << high << ".\n";
                continue;
            }
            return value;
        }
    }

    bool askSettings(Settings &s)
    {
        std::cout << "\n-----| CUSTOM GAME SETUP |-----\n";

        s.size = readNumber("Board size (" + std::string(1, '0' + MIN_SIZE) + " to " +
                                std::string(1, '0' + MAX_SIZE) + "): ",
                            MIN_SIZE, MAX_SIZE);
        if (s.size == -1)
            return false;

        if (s.size == MIN_WIN)
        {
            s.winLength = MIN_WIN; // only one possibility on a 3x3 board
            std::cout << "On a 3x3 board you need 3 in a row to win.\n";
        }
        else
        {
            std::string prompt = "How many in a row to win (" + std::string(1, '0' + MIN_WIN) +
                                 " to " + std::string(1, '0' + s.size) + "): ";
            s.winLength = readNumber(prompt, MIN_WIN, s.size);
            if (s.winLength == -1)
                return false;
        }

        std::cout << "\n" << s.size << "x" << s.size << " board, " << s.winLength
                  << " in a row to win.\n";
        std::cout << "Player 1 = ";
        printSymbol('X');
        std::cout << "   Player 2 = ";
        printSymbol('O');
        std::cout << "\n";
        return true;
    }

    // ---------------------------------------------------------------
    // Board
    // ---------------------------------------------------------------
    int digitsOf(int n)
    {
        int d = 1;
        while (n >= 10)
        {
            n /= 10;
            d++;
        }
        return d;
    }

    void drawBoard(const Grid &board, int n)
    {
        int width = digitsOf(n * n); // room for the biggest position number
        int pos = 1;

        std::cout << "\n";
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                char c = board[i][j];
                std::cout << " ";
                if (c == '\0')
                {
                    std::cout << std::setw(width) << pos;
                }
                else
                {
                    std::cout << std::string(width - 1, ' ');
                    printSymbol(c);
                }
                std::cout << " " << (j < n - 1 ? "|" : "");
                pos++;
            }
            std::cout << "\n";

            if (i < n - 1)
            {
                for (int j = 0; j < n; j++)
                {
                    std::cout << std::string(width + 2, '-') << (j < n - 1 ? "|" : "");
                }
                std::cout << "\n";
            }
        }
        std::cout << "\n";
    }

    // Returns 'X' or 'O' if that player has winLength in a row, otherwise '\0'.
    char findWinner(const Grid &board, int n, int winLength)
    {
        const int dRow[4] = {0, 1, 1, 1};
        const int dCol[4] = {1, 0, 1, -1}; // right, down, diagonal, anti-diagonal

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                char c = board[i][j];
                if (c == '\0')
                    continue;

                for (int d = 0; d < 4; d++)
                {
                    int count = 1;
                    int r = i + dRow[d];
                    int col = j + dCol[d];
                    while (count < winLength &&
                           r >= 0 && r < n && col >= 0 && col < n &&
                           board[r][col] == c)
                    {
                        count++;
                        r += dRow[d];
                        col += dCol[d];
                    }
                    if (count == winLength)
                        return c;
                }
            }
        }
        return '\0';
    }

    // ---------------------------------------------------------------
    // Gameplay
    // ---------------------------------------------------------------

    // Returns false if the input stream closed.
    bool takeTurn(Grid &board, int n, int player, std::vector<Move> &history)
    {
        char symbol = (player == 1 ? 'X' : 'O');

        while (true)
        {
            int position = readNumber("Player " + std::string(1, '0' + player) + " (" +
                                          std::string(1, symbol) + "): ",
                                      1, n * n);
            if (position == -1)
                return false;

            int row = (position - 1) / n;
            int col = (position - 1) % n;

            if (board[row][col] != '\0')
            {
                std::cout << "This position is already occupied. Try another position.\n";
                continue;
            }

            board[row][col] = symbol;
            Move m = {row, col, symbol};
            history.push_back(m);
            return true;
        }
    }

    // Plays one full game. Returns false if the input stream closed mid-game.
    bool playRound(const Settings &s, int startPlayer, std::vector<Move> &history)
    {
        Grid board(s.size, std::vector<char>(s.size, '\0'));
        history.clear();

        while (true)
        {
            drawBoard(board, s.size);

            char winnerSymbol = findWinner(board, s.size, s.winLength);
            if (winnerSymbol != '\0')
            {
                std::cout << "The winner is: Player " << (winnerSymbol == 'X' ? 1 : 2) << " (";
                printSymbol(winnerSymbol);
                std::cout << ")\n";
                break;
            }
            if ((int)history.size() == s.size * s.size)
            {
                std::cout << "A draw \n";
                break;
            }

            int player = (history.size() % 2 == 0) ? startPlayer : 3 - startPlayer;
            if (!takeTurn(board, s.size, player, history))
                return false;
        }
        std::cout << "\n\n----| GAME OVER |----" << std::endl;
        return true;
    }

    void replay(const Settings &s, const std::vector<Move> &history)
    {
        Grid board(s.size, std::vector<char>(s.size, '\0'));

        std::cout << "\n-------------| REPLAY |-------------\n";
        for (size_t k = 0; k < history.size(); k++)
        {
            board[history[k].row][history[k].col] = history[k].symbol;
            std::cout << "\nMove " << (k + 1);
            drawBoard(board, s.size);
            std::cout << "-----------------------------\n";
        }
    }

    // Returns 1-4, or 4 if the input stream closed.
    int postGameMenu()
    {
        std::cout << "-----| CUSTOM GAME MENU |-----\n";
        std::cout << "1. Play again (same settings)\n";
        std::cout << "2. Watch game replay\n";
        std::cout << "3. Change board size / win length\n";
        std::cout << "4. Back to main menu\n";

        int choice = readNumber("Enter your choice: ", 1, 4);
        return (choice == -1) ? 4 : choice;
    }
}

// -------------------------------------------------------------------
// Public entry point
// -------------------------------------------------------------------
void playCustomGame()
{
    Settings settings;
    if (!askSettings(settings))
        return;

    std::vector<Move> history;
    int startPlayer = 1;
    bool running = true;

    while (running)
    {
        if (!playRound(settings, startPlayer, history))
            return;

        bool inMenu = true;
        while (inMenu)
        {
            switch (postGameMenu())
            {
            case 1:
                startPlayer = 3 - startPlayer; // other player starts next round
                inMenu = false;
                break;
            case 2:
                replay(settings, history);
                break; // stay in this menu after the replay
            case 3:
                if (!askSettings(settings))
                    return;
                startPlayer = 3 - startPlayer;
                inMenu = false;
                break;
            case 4:
                running = false;
                inMenu = false;
                break;
            }
        }
    }
}