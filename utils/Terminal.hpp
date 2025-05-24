#ifndef UTILS_TERMINAL_HPP_INCLUDED
#define UTILS_TERMINAL_HPP_INCLUDED

#include <string>
#include "Enums.hpp"

using AttrType = unsigned int;

class Terminal
{
public:
    class Attr
    {
    public:
        static AttrType NORMAL;
        static AttrType UNDERLINE;
        static AttrType REVERSE;
        static AttrType DIM;
    };

    static void InitConsole();
    static void EndConsole();

    static void PrintIconAt(int row, int col, char icon, AttrType attr, ColorPair color);

    static void PrintMessage(std::string msg);
    static void ClearMessage();

    static void Refresh();

    static char GetCh();
    static Command GetCommand();
};

#endif  // UTILS_TERMINAL_HPP_INCLUDED
