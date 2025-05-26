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
    if (this->obj != nullptr) delete this->obj;

    switch (objType)
    {
        case ObjectType::PLAYER:
            this->obj = new Player(this);
            break;
        case ObjectType::BOX:
            this->obj = new Box(this);
            break;
        case ObjectType::GHOST:
            this->obj = new Ghost(this);
            break;
        default:
            this->obj = nullptr; // nothing
            break;
    }

    if (this->obj != nullptr) {
        ObjectType actualType = this->obj->GetType();  
        this->parent->objects[actualType].push_back(this->obj);
    }
    

    //////////   TODO END   ////////////////////////////////////
}

void Cell::InitObject(CellObjBase* obj)
{
    this->obj = obj;
    obj->parent = this;
}

void Cell::SwapObject(Cell* other)
{
    //////////     TODO     ////////////////////////////////////
    /** Implement object swapping.
     *  1. If this->obj exists: change parent of this->obj.
     *  2. If other->obj exists: change parent of other->obj.
     *  3. Swap this->obj and other->obj.
     */
    std::swap(this->obj, other->obj);
    if (this->obj) this->obj->parent = this;
    if (other->obj) other->obj->parent = other;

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
    int dr = 0, dc = 0;

    switch (dir)
    {
        case Direction::UP:    dr = -1; break;
        case Direction::DOWN:  dr = 1;  break;
        case Direction::LEFT:  dc = -1; break;
        case Direction::RIGHT: dc = 1;  break;
    }

    int newRow = this->row + dr;
    int newCol = this->col + dc;

    if (newRow < 0 || newRow >= parent->GetRowsize() ||
        newCol < 0 || newCol >= parent->GetColsize())
        return nullptr;

    return parent->GetCell(newRow, newCol);

    //////////   TODO END   ////////////////////////////////////
}
