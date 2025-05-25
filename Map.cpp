#include "Map.hpp"

#include <sstream>

#include <istream>
#include "utils/Terminal.hpp"

#include "cell/Cell.hpp"
#include "cell/Home.hpp"
#include "cell/Wall.hpp"
#include "cellobj/CellObjBase.hpp"
#include "cellobj/Player.hpp"

#include <algorithm>


Map::Map(Game* game) : parent(game), initialized(false)
{
    this->objects[ObjectType::BOX] = std::vector<CellObjBase*>();
    this->objects[ObjectType::PLAYER] = std::vector<CellObjBase*>();
    this->objects[ObjectType::GHOST] = std::vector<CellObjBase*>();
}


Map::~Map()
{
    //////////     TODO     ////////////////////////////////////
    /** Modify destructor if needed.
     */


    //////////   TODO END   ////////////////////////////////////
}


ObjectType str2objType(const std::string& str)
{
    if (str == "Box") return ObjectType::BOX;
    if (str == "Player") return ObjectType::PLAYER;
    if (str == "Ghost") return ObjectType::GHOST;
    throw std::runtime_error("Invalid object type");
}

/// @brief Initialize this map (only if this has not been initialized yet) by deserializing the map string.
/// @param rowsize number of rows of the level
/// @param colsize number of columns of the level
/// @param ist istream that contains the level information string
/// @note The usage of 'ist' is similar to that of std::cin, since they both inherit std::istream.
void Map::Initialize(int rowsize, int colsize, std::istream& ist)
{
    if (this->initialized) return;
    this->cells.resize(rowsize);

    std::string line;
    //////////     TODO     ////////////////////////////////////
    /** 1. Read cell map and construct each cell.
     *    - if home cell, add it to this->homes
     *  2. Initialize each object and its item.
     */
    std::getline(ist, line);
    // 1. 셀 구성
    for (int r = 0; r < rowsize; ++r) {
        std::getline(ist, line);
        this->cells[r].resize(colsize);

        for (int c = 0; c < colsize; ++c) {
            char ch = line[c];
            Cell* cell = nullptr;

            if (ch == '#') {
                cell = new Wall(this, r, c);
            } else if ('0' <= ch && ch <= '9') {
                int target = ch - '0';
                cell = new Home(this, r, c, target);
                this->homes.push_back(static_cast<Home*>(cell));
            } else {
                cell = new Cell(this, r, c);
            }

            this->cells[r][c] = cell;
        }
    }

    // 2. 오브젝트 파싱
    int numObjects;
    ist >> numObjects;
    ist.ignore();  // '\n' 무시

    for (int i = 0; i < numObjects; ++i) {
        std::getline(ist, line);
        std::istringstream iss(line);

        std::string objTypeStr;
        char itemChar;
        int col, row;

        iss >> objTypeStr >> itemChar >> col >> row;

        ObjectType objType = str2objType(objTypeStr);
        Cell* cell = this->cells[row][col];

        // 오브젝트 생성 및 아이템 생성
        cell->InitObject(objType);
        CellObjBase* obj = cell->GetObject();
        if (obj) obj->InitItem(itemChar);
    }

    this->initialized = true;
}


/// @brief Serialize the current map state.
/// @param ost 
/// @note The usage of 'ost' is similar to that of std::cout, since they both inherit std::ostream.
/// @note You can think of this function as the reverse of Initialize.
void Map::Serialize(std::ostream& ost) const
{
    int rowsize = this->GetRowsize();
    int colsize = this->GetColsize();
    ost << rowsize << " " << colsize << "\n";

    //////////     TODO     ////////////////////////////////////
    /** Serialize the current map state.
     *  Every object except for ghosts should be properly marked at the bottom of the text.
     *  Note: objects[] does not match the const-qualifier. Instead, use objects.at().
     */
    // 1. Map 아이콘 출력
    // 1. 셀 문자 출력 (맵 출력)
    for (int r = 0; r < rowsize; ++r) {
        for (int c = 0; c < colsize; ++c) {
            ost << this->cells[r][c]->GetIcon();
        }
        ost << "\n";
    }

    // 2. 오브젝트 출력 (Ghost 제외)
    int objCount = 0;
    for (const auto& [objType, objList] : this->objects) {
        if (objType == ObjectType::GHOST) continue;
        objCount += objList.size();
    }
    ost << objCount << "\n";

    for (const auto& [objType, objList] : this->objects) {
        if (objType == ObjectType::GHOST) continue;

        for (CellObjBase* obj : objList) {
            char icon = obj->GetIcon();
            int r = obj->parent->row;
            int c = obj->parent->col;
            ost << icon << " " << r << " " << c << "\n";
        }
    }

    //////////   TODO END   ////////////////////////////////////
}


/// @brief Print the entire map.
void Map::PrintAll() const
{
    int rowsize = this->GetRowsize();
    int colsize = this->GetColsize();
    for (int r = 0; r < rowsize; r++)
    {
        for (int c = 0; c < colsize; c++)
        {
            this->PrintCell(r, c);
        }
    }
    Terminal::Refresh();
}


/// @brief Print the cell at (row, col).
void Map::PrintCell(int row, int col) const
{
    this->cells[row][col]->Print();
}


/// @brief Check if the game is cleared.
bool Map::IsCleared() const
{
    //////////     TODO     ////////////////////////////////////
    /** Check if every home has the correct number as its item.
     */
    for (const Home* home : this->homes) {
        if (!home->IsCorrect()) {
            return false;
        }
    }
    return true;

    //////////   TODO END   ////////////////////////////////////
}


/// @brief Spawn every ghosts with the correct order.
void Map::SpawnGhosts()
{
    //////////     TODO     ////////////////////////////////////
    /** Sort this->equals to match spawning order.
     *  For every equal, evaluate left/upper expression, get result string, and spawn ghosts.
     */


    //////////   TODO END   ////////////////////////////////////
}


/// @brief Remove every ghosts.
void Map::RemoveGhosts()
{
    //////////     TODO     ////////////////////////////////////
    /** Remove every ghosts and clear this->objects[GHOST].
     */


    //////////   TODO END   ////////////////////////////////////    
}
