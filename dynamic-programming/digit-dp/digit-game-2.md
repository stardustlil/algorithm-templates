>由于科协里最近真的很流行数字游戏。
>
>某人又命名了一种取模数，这种数字必须满足各位数字之和 mod Nmod N 为 00。
>
>现在大家又要玩游戏了，指定一个整数闭区间 [a.b][a.b]，问这个区间内有多少个取模数。
>
>#### 输入格式
>
>输入包含多组测试数据，每组数据占一行。
>
>每组数据包含三个整数 a,b,Na,b,N。
>
>#### 输出格式
>
>对于每个测试数据输出一行结果，表示区间内各位数字和 mod Nmod N 为 00 的数的个数。
>
>#### 数据范围
>
>1≤a,b≤231−11≤a,b≤231−1,
>1≤N<1001≤N<100
>
>#### 输入样例：
>
>```
>1 19 9
>```
>
>#### 输出样例：
>
>```
>2
>```

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

int a , b , n;
vector<int> v;
int dp[15][110][2];
int dfs(int pos , int sum , bool lm)
{
    if(dp[pos][sum][lm] != -1) return dp[pos][sum][lm];
    if(pos == v.size())
    {
        return (sum % n == 0) ? 1 : 0;
    }
    int ans = 0 , up = lm ? v[pos]: 9;
    for(int i = 0 ; i <= up ; i ++)
    {
        ans += dfs(pos + 1 , sum + i , lm ? (i == up) : false);
    }
    dp[pos][sum][lm] = ans;
    return ans;
}

int cnt(int num)
{
    if(num == 0) return 1;
    memset(dp , -1 ,sizeof(dp));
    v.clear();
    while(num)
    {
        v.push_back(num % 10);
        num /= 10;
    }
    reverse(v.begin() , v.end());
    return dfs(0 , 0 , true);
}
void solve()
{
    while(cin >> a >> b >> n)
        cout << cnt(b) - cnt(a - 1) <<'\n';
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

