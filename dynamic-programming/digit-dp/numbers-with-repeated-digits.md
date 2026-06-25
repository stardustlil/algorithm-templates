>给定正整数 `n`，返回在 `[1, n]` 范围内具有 **至少 1 位** 重复数字的正整数的个数。
>
> 
>
>**示例 1：**
>
>```
>输入：n = 20
>输出：1
>解释：具有至少 1 位重复数字的正数（<= 20）只有 11 。
>```
>
>**示例 2：**
>
>```
>输入：n = 100
>输出：10
>解释：具有至少 1 位重复数字的正数（<= 100）有 11，22，33，44，55，66，77，88，99 和 100 。
>```
>
>**示例 3：**
>
>```
>输入：n = 1000
>输出：262
>```
>
> 
>
>**提示：**
>
>- `1 <= n <= 109`

```cpp
#include<bits/stdc++.h>
using namespace std;
const int N = 1 << 11;
int dp[2][2][N];
class Solution {
public:
    //给定一个数字n求1 ~ n之间至少有1位重复数字的个数
    int numDupDigitsAtMostN(int n) {
        int ans = n - cnt(n);
        return ans;
    }
    //完全没有重复数字的个数
    int cnt(int n)
    {
        memset(dp , -1 , sizeof(dp));
        vector<int> v;
        int t = n;
        while(t)
        {
            v.push_back(t % 10);
            t /= 10;
        }
        reverse(v.begin() , v.end());
        int len = v.size();
        // cout << "len : " << len <<' ';
        if(len  == 1)
        {
         //   cout << "return :" << n << endl;
            return n;
        }
        //首先解决少于len位的情况
        //len = 1   ans += 10;
        //len = 2   ans += 9 * 9;
        //len = 3   ans += 9 * 9 * 8;    
        //len = 4   ans += 9 * 9 * 8 * 7;
        int ans = 9;
        for(int i = 2 , t = 9 , s = 9; i <= len - 1; i ++)
        {
            t *= s;
            s --;
            ans += t;
        }
        //统计有n位的情况
        int status = (1 << 10) - 1;
        ans += dfs(true , true , 0 , status , v);
        return ans;
    }

    int dfs(bool f , bool lm , int pos , int status, vector<int> &v)
    {
        if(dp[f][lm][status] != -1) return dp[f][lm][status];
        if(pos == v.size()) return 1;
        int curr = v[pos];
        int ans = 0;
        //受限
        if(lm)
        {
            for(int i = (f ? 1 : 0) ; i <= curr ; i ++)
            {
                if((status & (1 << i)) != 0)
                {
                    if(i < curr)
                        ans += dfs(false , false , pos + 1 , status^(1 << i) , v);
                    if(i == curr)
                        ans += dfs(false , true , pos + 1 , status ^(1 << i) , v);
                }
            }
        }
        //不受限
        else
        {
            for(int i = (f ? 1 : 0) ; i < 10 ; i ++)
            {
                if((status & (1 << i)) != 0)
                {
                    ans += dfs(false , false , pos + 1 , status ^(1 << i), v);
                }
            }
        }
        dp[f][lm][status] = ans;
        return ans;
    }
};
```

