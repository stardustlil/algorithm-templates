>求给定区间 [X,Y][X,Y] 中满足下列条件的整数个数：这个数恰好等于 KK 个互不相等的 BB 的整数次幂之和。
>
>例如，设 X=15,Y=20,K=2,B=2X=15,Y=20,K=2,B=2，则有且仅有下列三个数满足题意：
>
>17=24+2017=24+20
>18=24+2118=24+21
>20=24+2220=24+22
>
>#### 输入格式
>
>第一行包含两个整数 XX 和 YY，接下来两行包含整数 KK 和 BB。
>
>#### 输出格式
>
>只包含一个整数，表示满足条件的数的个数。
>
>#### 数据范围
>
>1≤X≤Y≤231−11≤X≤Y≤231−1,
>1≤K≤201≤K≤20,
>2≤B≤102≤B≤10
>
>#### 输入样例：
>
>```
>15 20
>2
>2
>```
>
>#### 输出样例：
>
>```
>3
>```

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;


int x , y , k , b;
vector<int> v;
int mem[32][2][21];
int dfs(int pos , bool lm , int mk)
{
    if(mem[pos][lm][mk] != -1) return mem[pos][lm][mk];
    if(pos == v.size()) return mk == k ? 1 : 0;
    int curr = v[pos] , up = lm ? v[pos] : b - 1;
    int ans = 0;
    for(int i = 0 ; i <= min(up , 1) ; i ++)
    {
        ans += dfs(pos + 1 , lm && i == up , mk + (i == 1));
    }
    mem[pos][lm][mk] = ans;
    return ans;
}
int cnt(int num)
{
    v.clear();
    while(num)
    {
        v.push_back(num % b);
        num /= b;
    }
    memset(mem , -1, sizeof(mem));
    reverse(v.begin() , v.end());
    return dfs(0 , true , 0);
}
void solve()
{
    cin >> x >> y >> k >> b;
    cout << cnt(y) - cnt(x - 1);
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

