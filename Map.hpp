#ifndef MAP_HPP_INCLUDED
#define MAP_HPP_INCLUDED

#include <vector>
#include <map>

#include "cell/Cell.hpp"
#include "cell/Home.hpp"
#include "cellobj/Ghost.hpp"
#include "item/Equal.hpp"
class Game;

class Map
{
public:
    Game* parent;
private:
    bool initialized;
    std::vector<std::vector<Cell*>> cells;
public:
    std::map<ObjectType, std::vector<CellObjBase*>> objects;
    std::vector<Home*> homes;
    std::vector<Equal*> equals;

    Map(Game* game);
    ~Map();
    void Initialize(int rowsize, int colsize, std::istream& ist);
    void Serialize(std::ostream& ost) const;

    Cell* GetCell(int row, int col) const { return cells[row][col]; }
    int GetRowsize() const { return cells.size(); }
    int GetColsize() const { return cells[0].size(); }
    bool IsInitialized() const { return initialized; }

    void PrintAll() const;
    void PrintCell(int row, int col) const;

    bool IsCleared() const;

    void SpawnGhosts();
    void RemoveGhosts();
    int calcExpression(string str);
    int applyOper(int a, int b, char op);
};

#endif  // MAP_HPP_INCLUDED
