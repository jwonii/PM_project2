#ifndef CELLOBJ_GHOST_HPP_INCLUDED
#define CELLOBJ_GHOST_HPP_INCLUDED

#include "cellobj/CellObjBase.hpp"

class Ghost : public CellObjBase
{
public:
    Ghost(Cell* cell);

    //////////     TODO     ////////////////////////////////////
    /** Override virtual functions from CellObjBase.
     *  You don't have to override them if you want to keep using the CellObjBase functions.
     */

    /** Implement Ghost::GetType that returns GHOST (if needed).
     */

    /** Implement Ghost::GetAttr that returns DIM (if needed).
     */

    /** Implement Ghost::GetIcon (if needed).
     *  No default icon - return the item's icon.
     */

    virtual ObjectType GetType() const override { return ObjectType::GHOST; }
    virtual AttrType GetAttr() const override { return Terminal::Attr::DIM; }

    virtual char GetIcon() const override {
        return this->item ? this->item->GetIcon() : '?';
    }
    
    //////////   TODO END   ////////////////////////////////////
};

#endif  // CELLOBJ_GHOST_HPP_INCLUDED
