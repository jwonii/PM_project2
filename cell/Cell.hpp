#ifndef CELL_CELL_HPP_INCLUDED
#define CELL_CELL_HPP_INCLUDED

#include <memory>
#include <string>

#include "Enums.hpp"
#include "cellobj/CellObjBase.hpp"
class Map;

class Cell
{
protected:
    CellObjBase* obj = nullptr;

public:
    Map* parent;
    int row, col;

    Cell(Map* map, int row, int col);
    virtual ~Cell();

    void InitObject(ObjectType objType);

    // void InitObject(CellObjBase* obj); 

    void RemoveObject() { delete this->obj; this->obj = nullptr; }
    CellObjBase* GetObject() const { return this->obj; }
    void SwapObject(Cell* other);

    void Print() const;

    Cell* GetNeighbor(Direction dir) const;

    virtual CellType GetType() const { return CellType::CELL; }
    virtual AttrType GetAttr() const;
    virtual ColorPair GetColorPair() const;
    virtual char GetIcon() const;
    void ClearObject() {
        this->obj = nullptr;
    }
};

#endif  // CELL_CELL_HPP_INCLUDED
