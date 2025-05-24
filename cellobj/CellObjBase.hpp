#ifndef CELLOBJ_CELLOBJBASE_HPP_INCLUDED
#define CELLOBJ_CELLOBJBASE_HPP_INCLUDED

#include <string>
#include <memory>

#include "Enums.hpp"
#include "item/ItemBase.hpp"
#include "utils/Terminal.hpp"
class Cell;

class CellObjBase
{
protected:
    ItemBase* item = nullptr;

public:
    Cell* parent;

    CellObjBase(Cell* cell);
    virtual ~CellObjBase();

    void InitItem(char itemIcon);
    ItemBase* GetItem() const { return this->item; }

    bool TryMove(Direction dir);

    virtual ObjectType GetType() const = 0;
    virtual AttrType GetAttr() const { return Terminal::Attr::NORMAL; }
    virtual char GetIcon() const { return (this->item ? this->item->GetIcon() : ' '); }
};

#endif  // CELLOBJ_CELLOBJBASE_HPP_INCLUDED
