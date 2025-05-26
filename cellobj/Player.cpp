#include "cellobj/Player.hpp"
#include <iostream>

#include "Map.hpp"
#include "cell/Cell.hpp"

Player::Player(Cell* cell) : CellObjBase(cell)
{
}

// bool Player::TryMove(Direction dir)
// {
//     // Cell* neighbor = this->parent->GetNeighbor(dir);
//     // if (!neighbor || neighbor->GetType() == CellType::WALL) return false;

//     // if (neighbor->GetObject() != nullptr) return false;

//     // this->parent->SwapObject(neighbor);
//     // return true;
//     // std::cout << "[DEBUG][TryMove] called\n";

//     if (!(this->parent)) {
//         // std::cout << "[DEBUG][TryMove] this->parent is nullptr! (dangling player)\n";
//         return false;
//     }

//     Cell* neighbor = this->parent->GetNeighbor(dir);
//     if (!neighbor) {
//         // std::cout << "[DEBUG][TryMove] neighbor is nullptr\n";
//         return false;
//     }

//     if (neighbor->GetObject()) {
//         // std::cout << "[DEBUG][TryMove] neighbor already occupied\n";
//         return false;
//     }

//     // std::cout << "[DEBUG][TryMove] calling SwapObject\n";
//     this->parent->SwapObject(neighbor);

//     return true;
// }


bool Player::TryPush(Direction dir)
{
    //////////     TODO     ////////////////////////////////////
    /** Try to push other object and return if it actually pushed.
     *  1. Get a neighbor in that direction.
     *  2. If that neighbor exists, then check its cell type.
     *  3. If the neighbor is not Wall, then get its object.
     *  4. If the neighbor had an object, then TryMove that object in that direction and return the result.
     *  5. If any one of 2 to 4 is false, then return false.
     */

    if(!(parent->GetNeighbor(dir))) return false;
    if(parent->GetNeighbor(dir)->GetType() == CellType::WALL) return false;
    if(!(parent->GetNeighbor(dir)->GetObject())) return false;
    return ((parent->GetNeighbor(dir)->GetObject()->TryMove(dir)));





















    // Cell* current = this->parent;
    // Cell* neighbor = current->GetNeighbor(dir);
    // if (neighbor == nullptr || neighbor->GetType() == CellType::WALL) return false;

    // CellObjBase* target = neighbor->GetObject();

    // if (target == nullptr) {
    //     return this->TryMove(dir);
    // }`

    // if (!target->TryMove(dir)) return false;

    // return this->TryMove(dir);


//     if (!this->parent) {
//         // std::cerr << "[ERROR][TryPush] Player has no parent cell\n";
//         return false;
//     }

//     Cell* neighbor = this->parent->GetNeighbor(dir);
//     if (!neighbor || neighbor->GetType() == CellType::WALL) {
//         return false;
//     }

//     CellObjBase* target = neighbor->GetObject();
//     if (!target) {
//         // 빈 공간으로 이동
//         return this->TryMove(dir);
//     }

//     // 타겟을 먼저 이동시킴
//     bool targetMoved = target->TryMove(dir);
//     if (!targetMoved) {
//         return false;
//     }

//     // 타겟 이동 후 해당 위치가 정말 비었는지 재확인
//     if (neighbor->GetObject() != nullptr) {
//         // std::cerr << "[ERROR][TryPush] Neighbor still occupied after target move\n";
//         return false;
//     }

//     // 플레이어 이동
//     return this->TryMove(dir);

//     //////////   TODO END   ////////////////////////////////////
}

// //////////     TODO     ////////////////////////////////////
// /** If there are any overridden functions in Player.hpp, implement them.
//  */


//////////   TODO END   ////////////////////////////////////
