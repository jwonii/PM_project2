#ifndef ITEM_ITEMBASE_HPP_INCLUDED
#define ITEM_ITEMBASE_HPP_INCLUDED

#include <string>

#include "Enums.hpp"
class CellObjBase;

class ItemBase
{
public:
    CellObjBase* parent;

    ItemBase(CellObjBase* obj);
    virtual ~ItemBase() = default;

    //////////     TODO     ////////////////////////////////////
    /** If needed, you can implement some of these functions in this virtual class,
     *  and change them into non-pure virtual functions.
     */

    virtual ItemType GetType() const = 0;
    virtual char GetIcon() const = 0;

    //////////   TODO END   ////////////////////////////////////
};

#endif  // ITEM_ITEMBASE_HPP_INCLUDED
