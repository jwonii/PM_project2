#include "cell/Wall.hpp"

Wall::Wall(Map* map, int row, int col) : Cell(map, row, col)
{
}

//////////     TODO     ////////////////////////////////////
/** Define overrided functions from Wall.hpp.
 */

CellType Wall::GetType() const {
    return CellType::WALL;
}

AttrType Wall::GetAttr() const {
    AttrType attr = Terminal::Attr::REVERSE;
    if (this->obj) {
        attr |= this->obj->GetAttr();
    }
    return attr;
}

char Wall::GetIcon() const {
    return ' ';
}

ColorPair Wall::GetColorPair() const {
    if (this->obj && this->obj->GetType() == ObjectType::PLAYER) {
        return ColorPair::PLAYER_NORMAL;
    }
    else {
        return ColorPair::NORMAL;
    }
}
//////////   TODO END   ////////////////////////////////////
