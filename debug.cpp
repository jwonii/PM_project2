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

    // 왼쪽부터 순서대로 계산
    int result = nums[0];
    for (int i = 0; i < opers.size(); i++) {
        result = applyOper(result, nums[i + 1], opers[i]);
    }

    return result;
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

int main() {
    string input = "*5";  // 실제 의도: "3+32*1"
    cout << calcExpression(input) << endl;  // 결과: 35
    return 0;
}
