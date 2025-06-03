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
    return this->obj ? this->obj->GetIcon() : ' ';
}

ColorPair Wall::GetColorPair() const {
    return this->obj && this->obj->GetType() == ObjectType::PLAYER ? ColorPair::PLAYER_NORMAL : ColorPair::NORMAL;  
}
//////////   TODO END   ////////////////////////////////////
