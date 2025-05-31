#ifndef CELL_WALL_HPP_INCLUDED
#define CELL_WALL_HPP_INCLUDED

#include "cell/Cell.hpp"

class Wall : public Cell
{
public:
    Wall(Map* map, int row, int col);


    //////////     TODO     ////////////////////////////////////
    /** Override virtual functions from Cell.
     *  You don't have to override them if you want to keep using the Cell functions.
     */

    /** Implement Wall::GetAttr (if needed).
     *  Default attr is REVERSE, but if this cell has an object, then OR(|) with the object's attr.
     */

    /** Implement Wall::GetColorPair (if needed).
     *  Default ColorPair is NORMAL, but if this->object is a player, then return PLAYER_NORMAL.
     */

    /** Implement Cell::GetIcon (if needed).
     *  Default icon is ' ', but if this cell has an object, then return the object's icon.
     */
    CellType GetType() const override;
    AttrType GetAttr() const override;
    char GetIcon() const override;
    ColorPair GetColorPair() const override;

    //////////   TODO END   ////////////////////////////////////
};

#endif  // CELL_WALL_HPP_INCLUDED
