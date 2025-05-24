#include "cell/Cell.hpp"

#include <string>
#include "utils/Terminal.hpp"

#include "Map.hpp"
#include "cellobj/Box.hpp"
#include "cellobj/Player.hpp"

#include <stdexcept>

Cell::Cell(Map* map, int row, int col) : parent(map), row(row), col(col)
{
}

Cell::~Cell()
{
    //////////     TODO     ////////////////////////////////////
    /** Modify destructor if needed.
     */


    //////////   TODO END   ////////////////////////////////////
}

void Cell::InitObject(ObjectType objType)
{
    //////////     TODO     ////////////////////////////////////
    /** Initialize object.
     *  1. Delete existing object.
     *  2. Check objType and make corresponding object.
     *  3. push_back the object to the corresponding map->objects[].
     */


    //////////   TODO END   ////////////////////////////////////
}

void Cell::SwapObject(Cell* other)
{
    //////////     TODO     ////////////////////////////////////
    /** Implement object swapping.
     *  1. If this->obj exists: change parent of this->obj.
     *  2. If other->obj exists: change parent of other->obj.
     *  3. Swap this->obj and other->obj.
     */


    //////////   TODO END   ////////////////////////////////////
}

void Cell::Print() const
{
    Terminal::PrintIconAt(row, col, this->GetIcon(), this->GetAttr(), this->GetColorPair());
}

AttrType Cell::GetAttr() const
{
    AttrType attr = Terminal::Attr::NORMAL;
    if (this->obj)
        attr |= obj->GetAttr();
    return attr;
}

ColorPair Cell::GetColorPair() const
{
    ColorPair colorpair = ColorPair::NORMAL;
    if (this->obj && this->obj->GetType() == ObjectType::PLAYER)
        colorpair = ColorPair::PLAYER_NORMAL;
    return colorpair;
}

char Cell::GetIcon() const
{
    if (this->obj)
        return this->obj->GetIcon();
    else return ' ';
}

Cell* Cell::GetNeighbor(Direction dir) const
{
    //////////     TODO     ////////////////////////////////////
    /** Get neighbor of that direction.
     *  If the cell is placed at the border of the map and the direction is outside the map, return nullptr.
     *  Else return the neighbor cell.
     */


    //////////   TODO END   ////////////////////////////////////
}
