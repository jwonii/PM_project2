#include "item/Number.hpp"

#include <stdexcept>

Number::Number(CellObjBase* obj, int value) : ItemBase(obj), value(value)
{
    if (value < 0 || value > 9) throw std::runtime_error("Number construct error");
}

//////////     TODO     ////////////////////////////////////
/** If there are any overridden functions in Number.hpp, implement them.
 */
ItemType Number::GetType() const {
    return ItemType::NUMBER;
}

char Number::GetIcon() const {
    return '0' + this->value;
}

//////////   TODO END   ////////////////////////////////////
