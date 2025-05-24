#ifndef CELLOBJ_BOX_HPP_INCLUDED
#define CELLOBJ_BOX_HPP_INCLUDED

#include "cellobj/CellObjBase.hpp"

class Box : public CellObjBase
{
public:
    Box(Cell* cell);

    //////////     TODO     ////////////////////////////////////
    /** Override virtual functions from CellObjBase.
     *  You don't have to override them if you want to keep using the CellObjBase functions.
     */

    /** Implement Box::GetType that returns BOX.
     */

    /** Implement Box::GetAttr that returns NORMAL (if needed).
     */

    /** Implement Box::GetIcon (if needed).
     *  No default icon - return the item's icon.
     */

    //////////   TODO END   ////////////////////////////////////
};

#endif  // CELLOBJ_BOX_HPP_INCLUDED
