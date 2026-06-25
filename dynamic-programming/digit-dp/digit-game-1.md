>
>
>科协里最近很流行数字游戏。
>
>某人命名了一种不降数，这种数字必须满足从左到右各位数字呈非下降关系，如 123123，446446。
>
>现在大家决定玩一个游戏，指定一个整数闭区间 [a,b][a,b]，问这个区间内有多少个不降数。
>
>**注意：**不降数不能包含前导零。
>
>#### 输入格式
>
>输入包含多组测试数据。
>
>每组数据占一行，包含两个整数 aa 和 bb。
>
>#### 输出格式
>
>每行给出一组测试数据的答案，即 [a,b][a,b] 之间有多少不降数。
>
>#### 数据范围
>
>1≤a≤b≤231−11≤a≤b≤231−1
>
>#### 输入样例：
>
>```
>1 9
>1 19
>```
>
>#### 输出样例：
>
>```
>9
>18
>```

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;


int a , b;
vector<int> v;

int dp[15][11][2];
int dfs(int pos ,int pre , bool lm)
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
            if(i >= ) ans += dfs(pos + 1 , i , lm ? (i == up):(false));
        }
    }
    dp[pos][pre][lm] = ans;
    return ans;
}

int cnt(int num)
{
    if(num == 0) return 1;
    memset(dp , -1,sizeof(dp));
    v.clear();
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
   while(cin >> a >> b)
   {
        cout << cnt(b) - cnt(a - 1) <<'\n';
   }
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

