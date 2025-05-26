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

#include <iostream>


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
    // std::cerr << "[DEBUG][Map::~Map] Destructor called\n";
    
    // // 1. 모든 objects 벡터의 객체들을 삭제
    // // 주의: Cell에서 delete하면 이중삭제가 될 수 있으므로 여기서만 삭제
    // for (auto& [objType, objList] : this->objects) {
    //     std::cerr << "[DEBUG][Map::~Map] Deleting " << objList.size() 
    //               << " objects of type " << (int)objType << "\n";
        
    //     for (CellObjBase* obj : objList) {
    //         if (obj) {
    //             // Cell의 obj 포인터를 먼저 nullptr로 설정 (이중삭제 방지)
    //             if (obj->parent) {
    //                 obj->parent->ClearObject();  // protected 멤버이므로 직접 접근 가능
    //             }
    //             delete obj;
    //         }
    //     }
    //     objList.clear();
    // }
    
    // // 2. 모든 Cell들을 삭제
    // for (auto& row : this->cells) {
    //     for (Cell* cell : row) {
    //         if (cell) {
    //             std::cerr << "[DEBUG][Map::~Map] Deleting cell at (" 
    //                       << cell->row << "," << cell->col << ")\n";
    //             // cell->obj는 이미 위에서 nullptr로 설정됨
    //             delete cell;
    //         }
    //     }
    // }
    // this->cells.clear();
    
    // // 3. homes 벡터 정리 (이미 위에서 삭제된 포인터들이므로 clear만)
    // this->homes.clear();
    
    // std::cerr << "[DEBUG][Map::~Map] Destructor complete\n";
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

    // 2. 오브젝트 정보 파싱
    int numObjects;
    ist >> numObjects;
    ist.ignore();  // consume newline

    for (int i = 0; i < numObjects; ++i) {
        std::getline(ist, line);
        std::istringstream iss(line);

        std::string objTypeStr;
        char itemChar;
        int row, col;
        iss >> objTypeStr >> itemChar >> row >> col;


        ObjectType objType = str2objType(objTypeStr);
        Cell* cell = this->cells[row][col];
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
    // int rowsize = this->GetRowsize();
    // int colsize = this->GetColsize();
    // ost << rowsize << " " << colsize << "\n";

    // // 1. 셀 맵 출력
    // for (int r = 0; r < rowsize; ++r) {
    //     for (int c = 0; c < colsize; ++c) {
    //         Cell* cell = this->cells[r][c];
    //         if (!cell) {
    //             ost << ' '; // 안전장치
    //             continue;
    //         }
            
    //         // Home인 경우 숫자 출력, Wall인 경우 #, 일반 Cell인 경우 공백
    //         if (cell->GetType() == CellType::HOME) {
    //             Home* home = static_cast<Home*>(cell);
    //             ost << (char)('0' + home->GetTargetNumber());  // private 멤버이므로 getter 필요
    //         }
    //         else if (cell->GetType() == CellType::WALL) {
    //             ost << '#';
    //         }
    //         else {
    //             ost << ' ';
    //         }
    //     }
    //     ost << "\n";
    // }

    // // 2. 객체 정보 출력 (Ghost 제외)
    // std::vector<std::pair<std::string, CellObjBase*>> objectsToSerialize;
    
    // // const 문제 해결을 위해 안전하게 접근
    // try {
    //     if (this->objects.count(ObjectType::PLAYER) > 0) {
    //         const auto& players = this->objects.at(ObjectType::PLAYER);
    //         for (CellObjBase* obj : players) {
    //             if (obj && obj->parent) {
    //                 objectsToSerialize.push_back({"Player", obj});
    //             }
    //         }
    //     }
        
    //     if (this->objects.count(ObjectType::BOX) > 0) {
    //         const auto& boxes = this->objects.at(ObjectType::BOX);
    //         for (CellObjBase* obj : boxes) {
    //             if (obj && obj->parent) {
    //                 objectsToSerialize.push_back({"Box", obj});
    //             }
    //         }
    //     }
    // } catch (const std::exception& e) {
    //     std::cerr << "[ERROR][Serialize] Exception accessing objects: " << e.what() << "\n";
    // }

    // ost << objectsToSerialize.size() << "\n";

    // for (const auto& [typeStr, obj] : objectsToSerialize) {
    //     char itemIcon = obj->GetItem() ? obj->GetItem()->GetIcon() : '0';
    //     ost << typeStr << " " << itemIcon << " " 
    //         << obj->parent->row << " " << obj->parent->col << "\n";
    // }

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