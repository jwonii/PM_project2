#ifndef ITEM_OPERATOR_HPP_INCLUDED
#define ITEM_OPERATOR_HPP_INCLUDED

#include <iostream>

#include "item/ItemBase.hpp"

class Operator : public ItemBase
{
private:
    OpType op;

public:
    Operator(CellObjBase* obj, OpType op);

    //////////     TODO     ////////////////////////////////////
    /** Override virtual functions from ItemBase.
     *  You don't have to override them if you want to keep using the ItemBase functions.
     */

    /** Implement Operator::GetType that returns OPERATOR.
     */

    /** Implement Operator::GetIcon.
     *  Return one of the character '+', '-', '*' that matches this->op.
     */

    ItemType GetType() const override;
    char GetIcon() const override;
    //////////   TODO END   ////////////////////////////////////
};

#endif  // ITEM_OPERATOR_HPP_INCLUDED
