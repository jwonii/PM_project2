#include <string>

#include "utils/Terminal.hpp"
#include "Enums.hpp"

#include <ncurses.h>

void PrintAt(int row, int col, const std::string& str, AttrType attr, ColorPair color)
{
    attrset(attr);
    attron(COLOR_PAIR(color));
    mvprintw(row, col, "%s", str.c_str());
    attrset(Terminal::Attr::NORMAL);
    attron(ColorPair::NORMAL);
}

int main()
{
    Terminal::InitConsole();

    for (int i = 0; i < 6; i++)
    {
        ColorPair colorpair = (ColorPair)i;

        PrintAt(3*i+1, 1, "Normal", Terminal::Attr::NORMAL, colorpair);

        PrintAt(3*i+1, 13, "Underlined", Terminal::Attr::UNDERLINE, colorpair);

        PrintAt(3*i+1, 36, "Reversed", Terminal::Attr::REVERSE, colorpair);

        PrintAt(3*i+2, 1, "Dimmed", Terminal::Attr::DIM, colorpair);

        PrintAt(3*i+2, 13, "Underline | Dim", Terminal::Attr::UNDERLINE | Terminal::Attr::DIM, colorpair);

        PrintAt(3*i+2, 36, "Reverse | Dim", Terminal::Attr::REVERSE | Terminal::Attr::DIM, colorpair);
    }

    Terminal::PrintMessage("Press any key to exit...");
    Terminal::GetCh();
    Terminal::EndConsole();
    return 0;
}
