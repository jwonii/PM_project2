#include "cell/Wall.hpp"

Wall::Wall(Map* map, int row, int col) : Cell(map, row, col)
{
}

//////////     TODO     ////////////////////////////////////
/** Define overrided functions from Wall.hpp.
 */

CellType Wall::GetType() const
{
    return CellType::WALL;
}

AttrType Wall::GetAttr() const
{
    return Terminal::Attr::REVERSE;
}

char Wall::GetIcon() const
{
    return '#';
}
//////////   TODO END   ////////////////////////////////////
