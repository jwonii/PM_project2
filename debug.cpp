#include <string>
#include <algorithm>
#include <vector>
#include <iostream>

using namespace std;



int applyOper(int a, int b, char op) {
    switch (op) {
        case '*': return a * b;
        case '+': return a + b;
        case '-': return a - b;
    }
    return 0; // 혹시 모를 잘못된 입력 대비
}

int calcExpression(string str) {
    const string ops = "*+-";
    vector<int> opIdx = {-1};     // 연산자 인덱스
    vector<char> opers;           // 실제 연산자
    vector<int> nums;

    // 연산자 위치와 기호 저장
    for (int i = 0; i < str.size(); i++) {
        if (ops.find(str[i]) != string::npos) {
            opIdx.push_back(i);
            opers.push_back(str[i]);
        }
    }
    opIdx.push_back(str.size());

    // 숫자 추출 (자리수 역순 반영)
    for (int i = 0; i < opIdx.size() - 1; i++) {
        int temp = 0;
        for (int j = 0; j < opIdx[i+1] - opIdx[i] - 1; j++) {
            temp += (str[opIdx[i] + 1 + j] - '0') * pow(10, j);
        }
        nums.push_back(temp);
    }

    // 오른쪽부터 순서대로 계산
    int result = nums[opers.size()];
    for (int i = opers.size()-1; i >= 0; i--) {
        result = applyOper(result, nums[i], opers[i]);
    }

    return result;
}

// int main() {
//     string input = "320*3-2-";  
//     cout << calcExpression(input) << endl; 
//     return 0;
// }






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
//     return 0;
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
//     return init;
// }



//Serialize scrap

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