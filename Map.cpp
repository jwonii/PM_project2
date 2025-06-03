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
#include <string>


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

// int applyOper(int a, int b, char op) {
//     switch (op)
//     {
//     case '*':
//         return a*b;
//         break;
//     case '+':
//         return a+b;
//         break;
//     case '-':
//         return a-b;
//         break;
//     }
// }

// int calcExpression(string str) {
//     const string ops = "*+-";
//     vector<int> oper = {-1};
//     vector<int> num = {};
//     for (int i = 0; i < str.size(); i++) {
//         if (ops.find(str[i]) != string::npos) oper.push_back(i);
//     }
//     oper.push_back(str.size()-1);
//     for (int i = 0; i < oper.size()-1; i++) {
//         int temp = 0;
//         for (int j = 0; j < oper[i+1]-oper[i]; j++) {
//             temp += (str[oper[i]+1+j]-48) * pow(10, j);
//         }
//         num.push_back(temp);
//     }
//     int init = applyOper(num[num.size()-1], num[num.size()-2], str[oper[num.size()-1]]);
//     for (int i = num.size()-2; i > 0; i--) {
//         int temp = applyOper(init, num[i-1], str[oper[i]]);
//         init = temp;
//     }
// }

int applyOper(int a, int b, char op) {
    switch (op) {
        case '*': return a * b;
        case '+': return a + b;
        case '-': return a - b;
    }
    return 0; // 혹시
}

int calcExpression(string str) {
    const string ops = "*+-";
    vector<int> opIdx = {-1}; 
    vector<char> opers;
    vector<int> nums;

    for (int i = 0; i < str.size(); i++) {
        if (ops.find(str[i]) != string::npos) {
            opIdx.push_back(i);
            opers.push_back(str[i]);
        }
    }
    opIdx.push_back(str.size());

    for (int i = 0; i < opIdx.size() - 1; i++) {
        int temp = 0;
        for (int j = 0; j < opIdx[i+1] - opIdx[i] - 1; j++) {
            temp += (str[opIdx[i] + 1 + j] - '0') * pow(10, j);
        }
        nums.push_back(temp);
    }

    int result = nums[0];
    for (int i = 0; i < opers.size(); i++) {
        result = applyOper(result, nums[i + 1], opers[i]);
    }

    return result;
}

/// @brief Spawn every ghosts with the correct order.
void Map::SpawnGhosts()
{
    //////////     TODO     ////////////////////////////////////
    /** Sort this->equals to match spawning order.
     *  For every equal, evaluate left/upper expression, get result string, and spawn ghosts.
     */
    sort(this->equals.begin(), this->equals.end(), 
    [](Equal* a, Equal* b) {
        int aSum = a->parent->parent->row + a->parent->parent->col;
        int bSum = b->parent->parent->row + b->parent->parent->col;
        return aSum < bSum;
    });
    for (int i = 0; i < equals.size(); i++) {
        string left = equals[i]->GetExpression(Direction::LEFT);
        string up = equals[i]->GetExpression(Direction::UP);
        bool isleft = true;
        bool isup = true;
        bool lefthasconsec = true;
        bool uphasconsec = true;
        const string ops = "*+-";
        if(left[0] == '+' || left[0] == '-' || left[0] == '*') isleft = false;
        if(up[0] == '+' || up[0] == '-' || up[0] == '*') isup = false;
        if(left[left.size()-1] == '*') isleft = false;
        if(up[up.size()-1] == '*') isup = false;
        for (int i = 0; i < left.size(); ++i) {
            if (ops.find(left[i]) != string::npos && ops.find(left[i-1]) != string::npos) isleft = false;
        }
        for (int i = 0; i < up.size(); ++i) {
            if (ops.find(up[i]) != string::npos && ops.find(up[i-1]) != string::npos) isup = false;
        }
        if (isleft) {
            string leftCalc = to_string(calcExpression(left));
            Cell* curCell = equals[i]->parent->parent;
            for (char c : leftCalc) {
                Cell* nextCell = curCell->GetNeighbor(Direction::RIGHT);
                if (!nextCell->GetObject()) {
                    nextCell->InitObject(ObjectType::GHOST);
                    nextCell->GetObject()->InitItem(c);
                    curCell = nextCell;
                }
                if (nextCell->GetObject()->GetType() != ObjectType::GHOST) {
                    curCell = nextCell;
                    continue;
                }
                if (nextCell->GetObject()->GetType() == ObjectType::GHOST) {
                    if (nextCell->GetObject()->GetIcon() < c) {
                        auto& vec = this->objects[ObjectType::GHOST];
                        CellObjBase* target = nextCell->GetObject();
                        vec.erase(remove(vec.begin(), vec.end(), target), vec.end());
                        nextCell->RemoveObject();
                        nextCell->InitObject(ObjectType::GHOST);
                        nextCell->GetObject()->InitItem(c);
                        curCell = nextCell;
                    }
                    else {
                        curCell = nextCell;
                        continue;
                    }
                }
            }
        }
        if (isup) {
            string upCalc = to_string(calcExpression(up));
            Cell* curCell = equals[i]->parent->parent;
            for (char c : upCalc) {
                Cell* nextCell = curCell->GetNeighbor(Direction::DOWN);
                if (!nextCell->GetObject()) {
                    nextCell->InitObject(ObjectType::GHOST);
                    nextCell->GetObject()->InitItem(c);
                    curCell = nextCell;
                }
                if (nextCell->GetObject()->GetType() != ObjectType::GHOST) {
                    curCell = nextCell;
                    continue;
                }
                if (nextCell->GetObject()->GetType() == ObjectType::GHOST) {
                    if (nextCell->GetObject()->GetIcon() < c) {
                        auto& vec = this->objects[ObjectType::GHOST];
                        CellObjBase* target = nextCell->GetObject();
                        vec.erase(remove(vec.begin(), vec.end(), target), vec.end());
                        nextCell->RemoveObject();
                        nextCell->InitObject(ObjectType::GHOST);
                        nextCell->GetObject()->InitItem(c);
                        curCell = nextCell;
                    }
                    else {
                        curCell = nextCell;
                        continue;
                    }
                }
            }
        }
    }

    //////////   TODO END   ////////////////////////////////////
}


/// @brief Remove every ghosts.
void Map::RemoveGhosts()
{
    //////////     TODO     ////////////////////////////////////
    /** Remove every ghosts and clear this->objects[GHOST].
     */
    for (CellObjBase* c : this->objects[ObjectType::GHOST]) {
        if (c && c->parent) {
            c->parent->RemoveObject();
        }
    }
    this->objects.at(ObjectType::GHOST).clear();

    //////////   TODO END   ////////////////////////////////////    
}