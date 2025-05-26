//////////     TODO     ////////////////////////////////////
/** Implement the methods of your Home class
 */
#include "Home.hpp"
#include "../cellobj/CellObjBase.hpp"
#include "../item/ItemBase.hpp"
#include "../item/Number.hpp"

// Home::Home(Map* parent, int row, int col, int targetNumber)
//     : Cell(parent, row, col)
// {
//     this->targetNumber = targetNumber;
// }

// bool Home::IsCorrect() const {
//     if (this->obj == nullptr) return false;

//     ItemBase* item = this->obj->GetItem();
//     if (item == nullptr) return false;

//     if (item->GetType() != ItemType::NUMBER) return false;

//     Number* number = static_cast<Number*>(item);
//     return number->GetValue() == this->targetNumber;
// }

// char Home::GetIcon() const {
//     if (this->obj != nullptr) return this->obj->GetIcon();
//     return '0' + this->targetNumber;
// }

// AttrType Home::GetAttr() const
// {
//     AttrType attr = Terminal::Attr::UNDERLINE;
//     if (IsCorrect())
//         attr |= Terminal::Attr::DIM;
//     return attr;
// }



// ColorPair Home::GetColorPair() const {
//     if (this->obj == nullptr) return ColorPair::NORMAL;

//     bool correct = this->IsCorrect();

//     if (this->obj->GetType() == ObjectType::PLAYER)
//         return correct ? ColorPair::PLAYER_CORRECT : ColorPair::PLAYER_WRONG;
//     else
//         return correct ? ColorPair::CORRECT : ColorPair::WRONG;
// }


// //////////   TODO END   ////////////////////////////////////

Home::Home(Map* parent, int row, int col, int targetNumber)
    : Cell(parent, row, col)
{
    this->targetNumber = targetNumber;
}

HomeCheckResult Home::Check() const {
    if (this->obj == nullptr) return HomeCheckResult::EMPTY;

    ItemBase* item = this->obj->GetItem();
    if (item == nullptr) return HomeCheckResult::WRONG;
    if (item->GetType() != ItemType::NUMBER) return HomeCheckResult::WRONG;

    Number* number = static_cast<Number*>(item);
    return (number->GetValue() == this->targetNumber) 
           ? HomeCheckResult::CORRECT 
           : HomeCheckResult::WRONG;
}

bool Home::IsCorrect() const {
    return this->Check() == HomeCheckResult::CORRECT;
}

char Home::GetIcon() const {
    if (this->obj != nullptr) return this->obj->GetIcon();
    return '0' + this->targetNumber;
}

AttrType Home::GetAttr() const {
    AttrType attr = Terminal::Attr::UNDERLINE;
    if (!(this->obj)) {
        attr |= Terminal::Attr::DIM;
    }
    else {
        attr |= this->obj->GetAttr();
    }
    return attr;
}

ColorPair Home::GetColorPair() const {
    switch (this->Check()) {
        case HomeCheckResult::EMPTY:
            return ColorPair::NORMAL;
        case HomeCheckResult::CORRECT:
            return (this->obj->GetType() == ObjectType::PLAYER) 
                ? ColorPair::PLAYER_CORRECT 
                : ColorPair::CORRECT;
        case HomeCheckResult::WRONG:
        default:
            return (this->obj->GetType() == ObjectType::PLAYER) 
                ? ColorPair::PLAYER_WRONG 
                : ColorPair::WRONG;
    }
}