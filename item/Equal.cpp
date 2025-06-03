//////////     TODO     ////////////////////////////////////
/** Implement the methods of your Equal class
 */
#include "Equal.hpp"
#include "cellobj/CellObjBase.hpp"
#include "cell/Cell.hpp"
#include "Map.hpp"

Equal::Equal(CellObjBase* obj) : ItemBase(obj) {}

ItemType Equal::GetType() const {
    return ItemType::EQUALS;
}

char Equal::GetIcon() const {
    return '=';
}

string Equal::GetExpression(enum Direction dir) {
    Cell* gramps = this->parent->parent;
    string expression = "";
        while (true) {
        Cell* nextCell = gramps->GetNeighbor(dir);
        if (!nextCell) break;
        if (!(nextCell->GetObject())) break;
        if (!(nextCell->GetObject()->GetItem())) break;
        if (nextCell->GetObject()->GetItem()->GetType() == ItemType::EQUALS) break;
        expression += nextCell->GetIcon();
        gramps = nextCell;
    }
    return expression;
}


    // if (dir == Direction::UP) {
    //     int i = gramps->row;
    //     while(i >= 0) {
    //         Cell* cell = ancestor->GetCell(i, gramps->col);
    //         if(cell) {
    //             CellObjBase* obj = cell->GetObject();
    //             if (obj) {
    //                 ItemBase* item = obj->GetItem();
    //                 if (item) {
    //                     expression.insert(expression.begin(), cell->GetIcon());
    //                     i--;
    //                 }
    //             }
    //         }
    //     }
    // }
    // else if(dir == Direction::LEFT) {
    //     int i = gramps->col;
    //     while(i >= 0) {
    //         Cell* cell = ancestor->GetCell(gramps->row, i);
    //         if(cell) {
    //             CellObjBase* obj = cell->GetObject();
    //             if (obj) {
    //                 ItemBase* item = obj->GetItem();
    //                 if (item) {
    //                     expression.insert(expression.begin(), cell->GetIcon());
    //                     i--;
    //                 }
    //             }
    //         }
    //     }
    // }


//////////   TODO END   ////////////////////////////////////
