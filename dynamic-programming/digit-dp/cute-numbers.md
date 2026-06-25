># SAC#1 - 萌数
>
>## 题目背景
>
>本题由世界上最蒟蒻的 SOL 提供。
>
>寂月城网站是完美信息教室的官网。地址：<http://191.101.11.174/mgzd>。
>
>## 题目描述
>
>蒟蒻 SOL 居然觉得数很萌！
>
>好在在他眼里，并不是所有数都是萌的。只有满足“存在长度至少为 $2$ 的回文子串”的数是萌的——也就是说，$101$ 是萌的，因为 $101$ 本身就是一个回文数；$110$ 是萌的，因为包含回文子串 $11$；但是 $102$ 不是萌的，$1201$ 也不是萌的。
>
>现在 SOL 想知道从 $l$ 到 $r$ 的所有整数中有多少个萌数。
>
>由于答案可能很大，所以只需要输出答案对 $1000000007$（$10^9+7$）的余数。
>
>## 输入格式
>
>输入包含仅 $1$ 行，包含两个整数：$l$，$r$。
>
>## 输出格式
>
>输出仅 $1$ 行，包含一个整数，即为答案。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>1 100
>```
>
>### 样例输出 #1
>
>```
>10
>```
>
>## 样例 #2
>
>### 样例输入 #2
>
>```
>100 1000
>```
>
>### 样例输出 #2
>
>```
>253
>```
>
>## 提示
>
>记 $n$ 为 $r$ 在 $10$ 进制下的位数。
>
>对于 $10\%$ 的数据，$n \le 3$。
>
>对于 $30\%$ 的数据，$n \le 6$。
>
>对于 $60\%$ 的数据，$n \le 9$。
>
>对于全部的数据，$n \le 1000$，$l < r$。
>
>
>------------
>
>2024/2/4 添加一组 hack 数据。

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;
const int MOD = 1e9+7;


int dp[10010][11][11][2];
//计算不是萌数的个数(下标i ！= i- 1 && i ！= i- 2)
int dfs(string num , int pos , int pp , int p , bool lm)
{
    if(dp[pos][pp][p][lm] != -1) return dp[pos][pp][p][lm]; 
    if(pos == num.size()) return 1;
    int ans = 0;
    int curr = num[pos] - '0';
    //有限制选择
    if(lm)
    {   
        if(p == 10)
        {
            //不选择数字
            ans = (ans + dfs(num , pos + 1 , 10 , 10 , false))%MOD;
            //选择数字
            for(int i = 1 ; i < curr ; i ++) ans = (ans + dfs(num , pos + 1 , 10 , i, false))%MOD;
            ans = (ans + dfs(num , pos + 1, 10 , curr , true))%MOD;
        }
        else
        {
            for(int i = 0 ; i <= curr ; i ++)
            {
                if(i != pp && i != p)
                {
                    if(i < curr) 
                    {
                        ans = (ans + dfs(num , pos + 1 , p , i , false))%MOD;
                    }else if(i == curr)
                    {
                        ans = (ans + dfs(num , pos + 1 , p , curr, true))%MOD;
                    }else break;
                }               
            }
        }
    }
    //自由选择
    else
    {
        if(p == 10)
        {
            //还是不选
            ans = (ans + dfs(num , pos + 1 , p , 10 , false))%MOD;
            //无限制选
            for(int i = 1 ; i < 10 ; i ++)
            {
                ans = (ans + dfs(num , pos + 1 , p , i , false))%MOD;
            }
        }
        else
            for(int i = 0 ; i < 10 ; i ++)
            {
                if(i != pp && i != p)
                {
                    ans = (ans + dfs(num , pos + 1 , p , i , false))%MOD;
                }
            }
    }
    dp[pos][pp][p][lm] = ans;
    return ans;
}
//1 ~ num范围是萌数的个数
int cnt(string num)
{
    memset(dp , -1 , sizeof(dp));
    if((num[0]- '0') == 0) return 0;
    //先计算num%MOD的结果
    int n = num.size();
    ll res = 0;
    ll temp = 1;
    for(int i = n - 1; i >= 0 ; i --)
    {
        res = (res + temp *(num[i] - '0'))%MOD;
        temp = (temp * 10)%MOD;
    }
    //返回res - dfs()
    return (res - dfs(num , 0 , 10 , 10 , true) + MOD)%MOD;
}
//判断该数是否是萌数
bool check(string num)
{
    for(int i = 0 , p = -1 , pp = -2 ; i < num.size() ; i ++ , p ++ , pp ++)
    {
        if(p >=0 && num[i] == num[p]) return true;
        if(pp >= 0 && num[i] == num[pp]) return true;
    }
    return false;
}
void solve()
{
    string l , r; 
    cin >> l >> r;
    int ans = (cnt(r) - cnt(l) + MOD)%MOD;
    if(check(l))
    {
        ans = (ans + 1)%MOD;
    }
    cout << ans;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}

```

