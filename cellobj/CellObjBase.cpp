#include "cellobj/CellObjBase.hpp"

#include "Enums.hpp"
#include "Map.hpp"
#include "cell/Cell.hpp"
#include "item/Number.hpp"
#include "item/Operator.hpp"
#include "item/Equal.hpp"

CellObjBase::CellObjBase(Cell* cell) : parent(cell)
{
}

CellObjBase::~CellObjBase()
{
    //////////     TODO     ////////////////////////////////////
    /** Modify the destructor if needed.
     */


    //////////   TODO END   ////////////////////////////////////
}

bool CellObjBase::TryMove(Direction dir)
{
    //////////     TODO     ////////////////////////////////////
    /** Try to move and return if it actually moved.
     *  1. Get a neighbor in that direction
     *  2. If that neighbor exists, then check its cell type
     *  3. If the neighbor is not Wall, then get its object
     *  4. If the neighbor didn’t have any object, then
     *     swap between the neighbor and return true
     *  5. If any one of 2 to 4 is false, then return false
     */
    Cell* current = this->parent;
    Cell* neighbor = current->GetNeighbor(dir);

    // 경계 또는 벽이면 이동 불가
    if (neighbor == nullptr || neighbor->GetType() == CellType::WALL) return false;

    // 이미 객체가 있다면 이동 불가
    if (neighbor->GetObject() != nullptr) return false;

    // 이동 처리
    current->RemoveObject();
    neighbor->InitObject(this);
    return true;

    //////////   TODO END   ////////////////////////////////////
}

void CellObjBase::InitItem(char itemIcon)
{
    //////////     TODO     ////////////////////////////////////
    /** Create this->item.
     *  itemIcon == ‘+’: Create ADD operator.
     *  itemIcon == ‘-’: Create SUB operator.
     *  itemIcon == ‘*’: Create MUL operator.
     *  itemIcon == ‘=‘: Create equal, then push back into map->equals.
     *  ‘0’ <= itemIcon <= ‘9’: Create the corresponding number.
     *  ‘@’: Do nothing (this indicates an empty player).
     *  else: Don’t care (throwing runtime_error is best).
     */
    if ('0' <= itemIcon && itemIcon <= '9') {
        this->item = new Number(this, itemIcon - '0');
    } 
    else if (itemIcon == '+' || itemIcon == '-' || itemIcon == '*') {
        OpType optype;
        if (itemIcon == '+') optype = OpType::ADD;
        else if (itemIcon == '-') optype = OpType::SUB;
        else optype = OpType::MUL;
        this->item = new Operator(this, optype);
    } 
    else if (itemIcon == '=') {
        Equal* equal = new Equal(this);
        this->item = equal;

        Map* map = this->parent->parent;
        map->equals.push_back(equal);
    }
    else if (itemIcon == 'a') {
        this->item = new Number(this, 1);
    } 
    else if (itemIcon == 'o') {
        this->item = new Number(this, 0);
    } 
    else if (itemIcon == 'e') {
        this->item = new Number(this, 3);
    } 
    else if (itemIcon == '@') {
        this->item = nullptr;  // empty player
    } 
    else {
        throw std::runtime_error(std::string("Invalid item icon: ") + itemIcon);
    }

    //////////   TODO END   ////////////////////////////////////
}
