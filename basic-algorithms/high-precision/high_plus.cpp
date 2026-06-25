#include <iostream>
#include <string>
#include <algorithm> // 用于 reverse 函数
using namespace std;

string addStrings(string num1, string num2) {
    // 对齐两个字符串长度：在较短的数字前面补零
    if (num1.size() < num2.size())
        swap(num1, num2);  // 保证 num1 总是较长的那个

    while (num2.size() < num1.size())
        num2 = '0' + num2; // 在 num2 前面补零

    string result = ""; // 用于存储最终结果
    int carry = 0; // 存储进位

    // 从低位到高位逐位相加
    for (int i = num1.size() - 1; i >= 0; i--) {
        int sum = (num1[i] - '0') + (num2[i] - '0') + carry; // 相应位数字相加并加上进位
        carry = sum / 10;  // 进位值
        result += (sum % 10) + '0'; // 当前位的结果加入到结果字符串中
    }

    // 如果最终有进位，则添加到最前面
    if (carry)
        result += '1';

    // 由于从低位开始相加，结果是反向的，所以需要反转字符串
    reverse(result.begin(), result.end());

    return result;
}

int main() {
    string num1, num2;
    // 输入两个大数
    cin >> num1 >> num2;

    // 输出相加结果
    cout << addStrings(num1, num2) << endl;

    return 0;
}
