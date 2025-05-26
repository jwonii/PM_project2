#include "cellobj/Player.hpp"

#include "Map.hpp"
#include "cell/Cell.hpp"

Player::Player(Cell* cell) : CellObjBase(cell)
{
}

bool Player::TryMove(Direction dir)
{
    Cell* neighbor = this->parent->GetNeighbor(dir);
    if (!neighbor || neighbor->GetType() == CellType::WALL) return false;

    if (neighbor->GetObject() != nullptr) return false;

    this->parent->SwapObject(neighbor);
    return true;
}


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
    Cell* current = this->parent;
    Cell* neighbor = current->GetNeighbor(dir);
    if (neighbor == nullptr || neighbor->GetType() == CellType::WALL) return false;

    CellObjBase* target = neighbor->GetObject();

    if (target == nullptr) {
        return this->TryMove(dir);
    }

    if (!target->TryMove(dir)) return false;

    return this->TryMove(dir);

    //////////   TODO END   ////////////////////////////////////
}

//////////     TODO     ////////////////////////////////////
/** If there are any overridden functions in Player.hpp, implement them.
 */


//////////   TODO END   ////////////////////////////////////
