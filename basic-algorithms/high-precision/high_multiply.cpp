#include <iostream>
#include <vector>
#include <algorithm> // 用于 reverse 函数
using namespace std;

string multiplyStrings(string num1, string num2) {
    // 处理特殊情况，如果其中一个数是0，结果直接是0
    if (num1 == "0" || num2 == "0") return "0";

    int len1 = num1.size();
    int len2 = num2.size();
    vector<int> result(len1 + len2, 0); // 用于存储乘积的数组，长度为 len1 + len2

    // 从低位开始逐位相乘
    for (int i = len1 - 1; i >= 0; i--) {
        for (int j = len2 - 1; j >= 0; j--) {
            int mul = (num1[i] - '0') * (num2[j] - '0');  // 对应位相乘
            int sum = mul + result[i + j + 1]; // 加上之前的进位值
            
            result[i + j + 1] = sum % 10;      // 当前位保存个位数
            result[i + j] += sum / 10;         // 进位值加到前一位
        }
    }

    // 将结果数组转换为字符串，去掉前导零
    string resultStr = "";
    bool leadingZero = true;
    for (int num : result) {
        if (leadingZero && num == 0) continue; // 跳过前导零
        leadingZero = false; // 一旦遇到非零数，开始记录结果
        resultStr += to_string(num);
    }

    return resultStr;
}

int main() {
    string num1, num2;
    // 输入两个大数
    cin >> num1 >> num2;

    // 输出相乘结果
    cout << multiplyStrings(num1, num2) << endl;

    return 0;
}
