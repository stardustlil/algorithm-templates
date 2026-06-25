

```cpp
#include <bits/stdc++.h>

using namespace std;


class Solution {
public:
    int findMaxForm(vector<string>& strs, int m, int n) {
       return f2(strs , m , n);
    }
    //多维费用的0/1背包
    
    //返回字符串有多少个0/ 1。
    pair<int , int> count(string s)
    {
        int zeros = 0 , ones = 0;
        for(auto c : s) 
        {
            if(c == '0') zeros ++;
            else ones ++;
        }
        return {zeros , ones};
    }
    int mem[610][110][110];
    //递归函数定义：考虑字符串数组i位置希望0的数量不超过z ， 1的数量不超过o，最多有多少个字符串
    int dfs(vector<string> s , int i,int z , int o)
    {
        if(i < 0) return 0;
        if(mem[i+1][z+1][o+1] != -1) return mem[i+1][z+1][o+1];
        //选和不选i位置
        pair<int , int> p = count(s[i]);
        int c1 = dfs(s , i - 1 , z , o);
        int c2 = -1;
        if(p.first <= z && p.second <= o)
        {
            c2 =dfs(s , i - 1 , z- p.first , o - p.second) + 1;
        }
        mem[i+1][z+1][o+1] = max(c1 , c2); 
        return max(c1 , c2);
    }
    //dp[i][j][k] : 考虑前i个字符串，不超过j，k的数量***。
    int dp[610][110][110];

    int f(vector<string> s,int z , int o)
    {
        
        for(int i = 1 ; i <= s.size(); i++)
        {
            for(int j = 0 ; j <= z ; j++)
            {
                for(int k = 0 ; k <= o ; k ++)
                {
                    dp[i][j][k] = dp[i-1][j][k];
                    pair<int , int> p = count(s[i - 1]);
                    if(j >= p.first && k >= p.second) 
                    {
                        dp[i][j][k] = max(dp[i-1][j][k] , dp[i-1][j - p.first][k - p.second] + 1);
                    }
                }
            }
        }
        return dp[s.size()][z][o];
    }

    //空间压缩
    int dp2[2][110][110];
    int f2(vector<string> s,int z , int o)
    {
        int now = 1 , old = 0;
        for(int i = 1 ; i <= s.size(); i++)
        {
            swap(now , old);
            for(int j = 0 ; j <= z ; j++)
            {
                for(int k = 0 ; k <= o ; k ++)
                {
                    dp2[now][j][k] = dp2[old][j][k];
                    pair<int , int> p = count(s[i - 1]);
                    if(j >= p.first && k >= p.second) 
                    {
                        dp2[now][j][k] = max(dp2[old][j][k] , dp2[old][j - p.first][k - p.second] + 1);
                    }
                }
            }
        }
        return dp2[now][z][o];
    }
};

```

