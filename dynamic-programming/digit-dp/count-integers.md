>
>
>给你两个数字字符串 `num1` 和 `num2` ，以及两个整数 `max_sum` 和 `min_sum` 。如果一个整数 `x` 满足以下条件，我们称它是一个好整数：
>
>- `num1 <= x <= num2`
>- `min_sum <= digit_sum(x) <= max_sum`.
>
>请你返回好整数的数目。答案可能很大，请返回答案对 `109 + 7` 取余后的结果。
>
>注意，`digit_sum(x)` 表示 `x` 各位数字之和。
>
> 
>
>**示例 1：**
>
>```
>输入：num1 = "1", num2 = "12", min_num = 1, max_num = 8
>输出：11
>解释：总共有 11 个整数的数位和在 1 到 8 之间，分别是 1,2,3,4,5,6,7,8,10,11 和 12 。所以我们返回 11 。
>```
>
>**示例 2：**
>
>```
>输入：num1 = "1", num2 = "5", min_num = 1, max_num = 5
>输出：5
>解释：数位和在 1 到 5 之间的 5 个整数分别为 1,2,3,4 和 5 。所以我们返回 5 。
>```
>
> 
>
>**提示：**
>
>- `1 <= num1 <= num2 <= 1022`
>- `1 <= min_sum <= max_sum <= 400`

**注意事项：减法取模（a  - b + MOD）% MOD**

```cpp
#include <bits/stdc++.h>
using namespace std;
const int MOD = 1e9+7;
class Solution {
public:
    int dp[2][410][24];
    int dfs(bool limit,int sum ,int pos ,vector<int> &v , int min_s , int max_s)
    {
        if(dp[limit][sum][pos] != -1) return dp[limit][sum][pos];
        if(pos == v.size())
        {
            return (sum >= min_s && sum <= max_s) ? 1 : 0;
        }
        if(sum + (v.size() - pos)*9 < min_s) return 0;
        int ans = 0;
        int curr = v[pos];
        if(limit)
        {
            for(int i = 0 ; i < curr ; i ++)
            {
                if(sum + i <= max_s)ans = (ans + dfs(false , sum + i , pos + 1 , v , min_s , max_s))%MOD;
            }
            if(sum + curr <= max_s) ans = (ans + dfs(true , sum + curr , pos + 1, v , min_s , max_s))%MOD;
        }
        else
        {
            for(int i = 0 ; i < 10 ; i ++)
            {
                if(sum + i <= max_s) ans = (ans + dfs(false , sum + i , pos + 1 , v , min_s , max_s))%MOD;
            }
        }
        dp[limit][sum][pos] = ans;
        return ans;
    }

    int f(string &num , int min_sum , int max_sum)
    {
        memset(dp , -1 , sizeof(dp));
        vector<int> v;
        for(auto c : num)
        {
            v.push_back(c - '0');
        }
        //统计1~ v中有多少个数字数位和合法。
        return dfs(true, 0 , 0 , v , min_sum , max_sum);
    }
    
    int count(string num1, string num2, int min_sum, int max_sum) {
        int l = f(num2 , min_sum , max_sum);
        int r = f(num1 , min_sum , max_sum);
        int add = 0;
        for(auto c : num1)
        {
            add += c - '0';
        }    
        bool check = false;
        if(add >= min_sum && add <= max_sum) check = true;
        int ans = (l - r + MOD) %MOD;
        ans =(ans + (check ? 1 : 0))%MOD;
        return ans;
    }
};
```

