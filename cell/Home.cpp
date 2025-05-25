//////////     TODO     ////////////////////////////////////
/** Implement the methods of your Home class
 */
#include "Home.hpp"
#include "../cellobj/CellObjBase.hpp"
#include "../item/ItemBase.hpp"
#include "../item/Number.hpp"

Home::Home(Map* parent, int row, int col, int targetNumber)
    : Cell(parent, row, col)
{
    this->targetNumber = targetNumber;
}

bool Home::IsCorrect() const {
    if (this->obj == nullptr) return false;

    ItemBase* item = this->obj->GetItem();
    if (item == nullptr) return false;

    if (item->GetType() != ItemType::NUMBER) return false;

    Number* number = static_cast<Number*>(item);
    return number->GetValue() == this->targetNumber;
}

char Home::GetIcon() const {
    if (this->obj != nullptr) return this->obj->GetIcon();
    return '0' + this->targetNumber;
}


//////////   TODO END   ////////////////////////////////////