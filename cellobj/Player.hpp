#ifndef CELLOBJ_PLAYER_HPP_INCLUDED
#define CELLOBJ_PLAYER_HPP_INCLUDED

#include "Enums.hpp"
#include "cellobj/CellObjBase.hpp"

class Player : public CellObjBase
{
public:
    Player(Cell* cell);

    bool TryPush(Direction dir);
    // bool TryMove(Direction dir);



    //////////     TODO     ////////////////////////////////////
    /** Override virtual functions from CellObjBase.
     *  You don't have to override them if you want to keep using the CellObjBase functions.
     */

    /** Implement Player::GetType that returns PLAYER (if needed).
     */

    /** Implement Player::GetAttr that returns NORMAL (if needed).
     */

    /** Implement Player::GetIcon (if needed).
     *  Default icon is ' ', but if the player has an item, then return the item's icon.
     */
    virtual ObjectType GetType() const override { return ObjectType::PLAYER; }
    virtual AttrType GetAttr() const override { return Terminal::Attr::NORMAL; }
    virtual char GetIcon() const override {
        return this->item ? this->item->GetIcon() : '@';
    }    

    //////////   TODO END   ////////////////////////////////////
};

#endif  // CELLOBJ_PLAYER_HPP_INCLUDED
