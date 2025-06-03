//////////     TODO     ////////////////////////////////////
/** Declare your Equal class
 */
#ifndef ITEM_EQUAL_HPP_INCLUDED
#define ITEM_EQUAL_HPP_INCLUDED

#include "item/ItemBase.hpp"
#include <string>
using namespace std;

class Equal : public ItemBase
{
public:
    Equal(CellObjBase* obj);

    ItemType GetType() const override;
    char GetIcon() const override;
    string GetExpression(enum Direction dir);
    
};

#endif


//////////   TODO END   ////////////////////////////////////
