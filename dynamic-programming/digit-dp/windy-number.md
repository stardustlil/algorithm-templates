># [SCOI2009] windy 数
>
>## 题目背景
>
>windy 定义了一种 windy 数。
>
>## 题目描述
>
>不含前导零且相邻两个数字之差至少为 $2$ 的正整数被称为 windy 数。windy 想知道，在 $a$ 和 $b$ 之间，包括 $a$ 和 $b$ ，总共有多少个 windy 数？
>
>## 输入格式
>
>输入只有一行两个整数，分别表示 $a$ 和 $b$。
>
>## 输出格式
>
>输出一行一个整数表示答案。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>1 10
>```
>
>### 样例输出 #1
>
>```
>9
>```
>
>## 样例 #2
>
>### 样例输入 #2
>
>```
>25 50
>```
>
>### 样例输出 #2
>
>```
>20
>```
>
>## 提示
>
>#### 数据规模与约定
>
>对于全部的测试点，保证 $1 \leq a \leq b \leq 2 \times 10^9$。

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;



int dp[2][2][15][15];
int dfs(bool lm ,bool c,int pos , int pre , vector<int> &v)
{       
    if(dp[lm][c][pos][pre] != -1) return dp[lm][c][pos][pre];
    if(pos == v.size()) return (c ? 1 : 0);
    int curr = v[pos] , ans = 0;
    if(lm)
    {
        if(!c) //第一次选
        {
            //不选
            ans += dfs(false , false , pos + 1 , 10 , v);
            //选
            for(int i = 1 ; i < curr ; i ++)
            {
                ans += dfs(false , true , pos + 1 , i ,v);
            }
            //选最大的
            ans += dfs(true , true , pos + 1 , curr , v);
        }
        else  //选过受限
        {
            for(int i = 0 ; i < 10 ; i ++)
            {
                if(abs(i - pre) >= 2)
                {
                    if(i < curr) ans += dfs(false , true , pos + 1 ,i,v);
                    else if(i == curr) ans += dfs(true , true , pos + 1 , curr , v);
                    else break;
                }
            }
        }
    }
    //不受限
    else
    {
        if(!c)
        {
            //不选
            ans += dfs(false , false , pos + 1 , 10 , v);
            //不受限选
            for(int i = 1 ; i < 10 ; i ++) ans += dfs(false , true , pos + 1 , i , v);
        }else
        {
            for(int i = 0 ; i < 10 ; i ++)
            {
                if(abs(i - pre) >= 2)
                {
                    ans += dfs(false , true , pos + 1 , i , v);
                }
            }
        }
    }
    dp[lm][c][pos][pre] = ans;
    return ans;
}
int cnt(int num)
{
    memset(dp , -1 , sizeof(dp));
    if(num == 0) return 0;
    if(num == 1) return 1; 
    vector<int> v;
    while(num)
    {
        v.push_back(num % 10);
        num /= 10;
    }    
    reverse(v.begin() , v.end());
    return dfs(true,false , 0 , 10 , v);   
}

void solve()
{
    int a , b; cin >> a >> b;
    cout << cnt(b) - cnt(a - 1);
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

**精简代码**

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

int a , b;
vector<int> v;
int dp[15][11][2];
int dfs(int pos , int pre , int lm)
{
    if(dp[pos][pre][lm] != -1) return dp[pos][pre][lm];
    if(pos == v.size()) return 1;
    int ans = 0 , up = lm ? v[pos]:9; 
    if(pre == 10)
    {
        ans += dfs(pos + 1 , 10 , false);
        for(int i = 1 ; i <= up ; i ++) ans += dfs(pos + 1 , i , lm ? (i == up):(false));
    }else
    {
        for(int i = 0 ; i <= up ; i ++)
        {
            if(abs(i - pre) >= 2) ans += dfs(pos + 1 , i , lm ? (i == up):(false));
        }
    }
    dp[pos][pre][lm] = ans;
    return ans;
}

int cnt(int num)
{
    v.clear();
    memset(dp , -1 , sizeof(dp));
    while(num) 
    {
        v.push_back(num % 10);
        num /= 10;
    }
    reverse(v.begin() , v.end());
    return dfs(0 , 10 , true);  
}

void solve()
{
    cin >> a >> b;    
    cout << cnt(b) - cnt(a - 1);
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

