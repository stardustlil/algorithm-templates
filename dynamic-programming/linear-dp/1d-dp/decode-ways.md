## [解码方法](https://leetcode.cn/problems/decode-ways/)

## 法1: 记忆化搜索

```cpp
class Solution {
public:
    int numDecodings(string s) {
        return dfs(s , 0);
    }

    //递归含义：dfs(i) : 从下标i开始，有多少种转化方法。
    //(1) 转化一个 ans += dfs(i +1);
    //(2) 转化两个 ans += dfs(i + 2);
    //(3) 如果s[i] == '0' 返回0.
    int mem[110];
    int dfs(string s, int i)
    {
        if(mem[i]) return mem[i];
        if(i >= s.length())
        {
            mem[i] = 1;
            return 1;
        }
        int ans = 0;
        if(s[i] == '0')
        {
            mem[i] = 0;
            return 0;
        }
        else
        {
            ans += dfs(s ,i + 1);
            if(i + 1 < s.length() && (s[i]-'0')*10 + s[i + 1] -'0' <= 26)
            {
                ans += dfs(s , i + 2);
            }
        }
        mem[i] = ans;
        return ans;
    }
};
```



## 法2 递推

```cpp
class Solution {
public:
    int numDecodings(string s) {
        return solve(s , 0);
    }

    //递归含义：dfs(i) : 从下标i开始，有多少种转化方法。
    //(1) 转化一个 ans += dfs(i +1);
    //(2) 转化两个 ans += dfs(i + 2);
    //(3) 如果s[i] == '0' 返回0.
 // mem[N];  
 // int dfs(string s, int i)
 // {
 //     if(mem[i]) return mem[i];
 //     if(i >= s.length())
 //     {
 //         mem[i] = 1;
 //         return 1;
 //     }
 //     int ans = 0;
 //     if(s[i] == '0')
 //     {
 //         mem[i] = 0;
 //         return 0;
 //     }
 //     else
 //     {
 //         ans += dfs(s ,i + 1);
 //         if(i + 1 < s.length() && (s[i]-'0')*10 + s[i + 1] -'0' <= 26)
 //         {
 //             ans += dfs(s , i + 2);
 //         }
 //     }
 //     mem[i] = ans;
 //     return ans;
 // }
    int dp[110];
    int solve(string s , int i)
    {
        int len = s.length();
        dp[len] = 1;
        for(int j = len - 1; j >= 0 ; j--)
        {
            if(s[j] == '0') dp[j] = 0;
            else
            {
                dp[j] += dp[j + 1];
                if(j + 1 < len && (s[j]-'0')*10 + s[j + 1] -'0' <= 26)
                {
                    dp += dp[j + 2];
                }
            }
        }
        return dp[i];
    }
};

```

加强版

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numDecodings(string s) {
        return f(s) % mod;
    }

    long long mod = 1e9 + 7;
    
    // 动态规划实现
    long long dp[100010];  // 存储从 i 到字符串末尾的解码方式数
    
    long long cur , ne , nene;
    long long f(string s) {
        int len = s.length();
        
        // 初始化 dp[len] = 1，因为空字符串有 1 种解码方式
        dp[len] = 1;

        // 从倒数第二个字符开始遍历，直到第一个字符
        for (int i = len - 1; i >= 0; i--) {
            if (s[i] == '0') {
                dp[i] = 0;  // 当前字符为 '0' 时不能解码
            } else {
                // (2) i 单独转
                dp[i] = dp[i + 1] * (s[i] == '*' ? 9 : 1);  // 如果是 '*'，有 9 种可能的解码方式
                
                // (3) i 和 i+1 不单转
                if (i + 1 < len) {
                    if (s[i] != '*') {
                        if (s[i + 1] != '*') {
                            // 只有在两位数字小于等于 26 时才有效
                            if ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26) {
                                dp[i] += dp[i + 2];
                            }
                        } else {
                            if (s[i] == '1') dp[i] += 9 * dp[i + 2];  // '1*' 的情况
                            if (s[i] == '2') dp[i] += 6 * dp[i + 2];  // '2*' 的情况
                        }
                    } else {
                        if (s[i + 1] != '*') {
                            if (s[i + 1] - '0' <= 6) dp[i] += 2 * dp[i + 2];  // '*1' 到 '*6'
                            else dp[i] += dp[i + 2];  // '*7' 到 '*9'
                        } else {
                            dp[i] += 15 * dp[i + 2];  // '* *' 的情况，共有 15 种可能
                        }
                    }
                }
            }

            dp[i] %= mod;  // 保证结果在模数范围内
        }

        return dp[0];  // 返回从第 0 个位置开始的解码方式数
    }
};


```

滚动优化版本

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numDecodings(string s) {
        return f(s) % mod;
    }

    long long mod = 1e9 + 7;

    // 动态规划实现
    long long dp[100010];  // 存储从 i 到字符串末尾的解码方式数

    long long f(string s) {
        int len = s.length();

        // 初始化 dp[len] = 1，因为空字符串有 1 种解码方式
        long long cur = 0 , ne = 1 , ne2 = 0;

        // 从倒数第二个字符开始遍历，直到第一个字符
        for (int i = len - 1; i >= 0; i--) {
            if (s[i] == '0') {
                cur = 0;  // 当前字符为 '0' 时不能解码
            } else {
                // (2) i 单独转
                cur = ne * (s[i] == '*' ? 9 : 1);  // 如果是 '*'，有 9 种可能的解码方式

                // (3) i 和 i+1 不单转
                if (i + 1 < len) {
                    if (s[i] != '*') {
                        if (s[i + 1] != '*') {
                            // 只有在两位数字小于等于 26 时才有效
                            if ((s[i] - '0') * 10 + (s[i + 1] - '0') <= 26) {
                                cur += ne2;
                            }
                        } else {
                            if (s[i] == '1') cur += 9 * ne2;  // '1*' 的情况
                            if (s[i] == '2') cur += 6 * ne2;  // '2*' 的情况
                        }
                    } else {
                        if (s[i + 1] != '*') {
                            if (s[i + 1] - '0' <= 6) cur += 2 * ne2;  // '*1' 到 '*6'
                            else cur += ne2;  // '*7' 到 '*9'
                        } else {
                            cur += 15 * ne2;  // '* *' 的情况，共有 15 种可能
                        }
                    }
                }
            }

            cur %= mod;  // 保证结果在模数范围内
        ne2 = ne , ne = cur;
        }

        return cur;  // 返回从第 0 个位置开始的解码方式数
    }
};
```

