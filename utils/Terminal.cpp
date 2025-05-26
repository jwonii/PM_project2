#include "utils/Terminal.hpp"

#include <stdexcept>
#include <string>


#ifdef INTERACTIVE

#include <ncurses.h>

AttrType Terminal::Attr::NORMAL = A_NORMAL;
AttrType Terminal::Attr::UNDERLINE = A_UNDERLINE;
AttrType Terminal::Attr::REVERSE = A_REVERSE;
AttrType Terminal::Attr::DIM = A_DIM;

void Terminal::InitConsole()
{
    initscr();
    int row, col;
    getmaxyx(stdscr, row, col);
    if (row <= 25 || col <= 50) throw std::runtime_error("Row and column of the terminal screen should be greater than 25 and 50.");
    start_color();
    keypad(stdscr, true);
    noecho();
    // nodelay(stdscr, true);
    curs_set(0);

    init_pair((short)ColorPair::NORMAL, COLOR_WHITE, COLOR_BLACK);
    init_pair((short)ColorPair::CORRECT, COLOR_GREEN, COLOR_BLACK);
    init_pair((short)ColorPair::WRONG, COLOR_RED, COLOR_BLACK);
    init_pair((short)ColorPair::PLAYER_NORMAL, COLOR_WHITE, COLOR_BLUE);
    init_pair((short)ColorPair::PLAYER_CORRECT, COLOR_GREEN, COLOR_BLUE);
    init_pair((short)ColorPair::PLAYER_WRONG, COLOR_RED, COLOR_BLUE);

    move(0, 0);
    clear();
}

void Terminal::EndConsole()
{
    resetterm();
    endwin();
}

/// @brief Print icon at given location.
/// @param row 
/// @param col 
/// @param icon 
/// @param attr 
/// @param color 
void Terminal::PrintIconAt(int row, int col, char icon, AttrType attr, ColorPair color)
{
    attrset(attr);
    attron(COLOR_PAIR(color));
    mvaddch(row, col, icon);
    attrset(Attr::NORMAL);
    attron(ColorPair::NORMAL);
}

void Terminal::PrintMessage(std::string msg)
{
    mvprintw(22, 0, "%s", msg.c_str());
}

void Terminal::ClearMessage()
{
    int r, c;
    getyx(stdscr, r, c);
    for (int i = 20; i <= 25; i++)
    {
        move(i, 0);
        clrtoeol();
    }
    move(r, c);
}

void Terminal::Refresh()
{
    refresh();
}

char Terminal::GetCh()
{
    return getch();
}

#else  // NOT INTERACTIVE

#include <iostream>
#include <sstream>
#include <cstring>
#include <cmath>

char screen[26][51*3];

AttrType Terminal::Attr::NORMAL = 0;
AttrType Terminal::Attr::UNDERLINE = 1U << 17;
AttrType Terminal::Attr::REVERSE = 1U << 18;
AttrType Terminal::Attr::DIM = 1U << 20;

void Terminal::InitConsole()
{
    for (int i = 0; i < 26; i++)
    {
        for (int j = 0; j < 51 * 3; j++)
        {
            screen[i][j] = ' ';
        }
    }
}
void Terminal::EndConsole() {}

char attr2char(AttrType attr)
{
    unsigned int underline = (attr & Terminal::Attr::UNDERLINE) >> 17;
    unsigned int reverse = (attr & Terminal::Attr::REVERSE) >> 18;
    unsigned int dim = (attr & Terminal::Attr::DIM) >> 20;
    unsigned int flags = dim * 4 + reverse * 2 + underline;
    return '`' + flags;
}

char color2char(ColorPair color)
{
    if (color == ColorPair::NORMAL) return ' ';
    if (color == ColorPair::CORRECT) return 'o';
    if (color == ColorPair::WRONG) return 'x';
    if (color == ColorPair::PLAYER_NORMAL) return '@';
    if (color == ColorPair::PLAYER_CORRECT) return 'O';
    if (color == ColorPair::PLAYER_WRONG) return 'X';
    return 'N';
}

void Terminal::PrintIconAt(int row, int col, char icon, AttrType attr, ColorPair color)
{
    screen[row][col * 3] = attr2char(attr);
    screen[row][col * 3 + 1] = color2char(color);
    screen[row][col * 3 + 2] = icon;
}

void Terminal::PrintMessage(std::string msg)
{
    std::istringstream iss { msg };
    std::string line;
    for (int i = 22; i <= 25; i++)
    {
        if (!std::getline(iss, line)) break;
        strncpy(screen[i], line.c_str(), std::min((int)line.length(), 50*3));
    }
}

void Terminal::ClearMessage()
{
    for (int i = 22; i <= 25; i++)
    {
        for (int j = 0; j <= 50 * 3; j++)
        {
            screen[i][j] = ' ';
        }
    }
}

void Terminal::Refresh()
{
    for (int i = 0; i <= 25; i++)
    {
        for (int j = 0; j <= 50 * 3; j++)
        {
            std::cout << screen[i][j];
        }
        std::cout << std::endl;
    }
}

// char Terminal::GetCh()
// {
//     char ch;
//     std::cin >> ch;
//     return ch;
// }

char Terminal::GetCh()
{
    char ch;
    if (!(std::cin >> ch)) {
        // 입력이 더 이상 없는 경우: q를 누른 것으로 간주
        return 'q'; // 또는 return 'Q';
    }
    return ch;
}

#endif

Command Terminal::GetCommand()
{
    char ch = GetCh();
    switch (ch)
    {
        case 'w':
        case 'W':
            return Command::UP;
        case 'a':
        case 'A':
            return Command::LEFT;
        case 's':
        case 'S':
            return Command::DOWN;
        case 'd':
        case 'D':
            return Command::RIGHT;
        case 'z':
        case 'Z':
            return Command::UNDO;
        case 'r':
        case 'R':
            return Command::RESTART;
        case 'q':
        case 'Q':
            return Command::EXIT;
        default:
            return Command::NONE;
    }
}
