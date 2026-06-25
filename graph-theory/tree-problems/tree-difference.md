# 1.点差分

>$$
>sum[a] + 1 , sum[b] +1 , sum[lca(a , b)] - 1, sum[fa[lca(a , b)]] - 1
>$$

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;
const int N = 5e4+10;

vector<int>g[N];
int deep[N] , st[N][20];
int sum[N];
void dfs(int u , int fa)
{
    deep[u] = deep[fa] + 1;
    st[u][0] = fa;
    for(int i = 1 ;  i < 20 ; i ++)
    {
        st[u][i] = st[st[u][i - 1]][i - 1];
    }
    for(int v : g[u])
    {
        if(v == fa) continue;
        dfs(v , u);
    }
}

int lca(int a , int b)
{
    if(deep[a] < deep[b]) swap(a , b);
    for(int i = 19 ; i >= 0 ; i --)
    {
        if(deep[st[a][i]] >= deep[b]) a = st[a][i];
    }
    if(a == b) return a;
    for(int i = 19 ; i >= 0 ; i --)
    {
        if(st[a][i] != st[b][i]) 
        {
            a = st[a][i];
            b = st[b][i];
        }
    }
    return st[a][0];
}
int ans = 0;

void dfs2(int u , int fa)
{
    for(int v : g[u])
    {
        if(v == fa) continue;
        dfs2(v, u);
        sum[u] += sum[v];
    }
    ans = max(ans , sum[u]);
}


void solve() {
    int n , k;  cin >> n >> k;
    for(int i = 1; i < n ; i ++)
    {
        int u , v;  cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(1 , 0);
    for(int i = 0 ; i < k ; i ++)
    {
        int a , b;  cin >> a >> b;
        sum[a] ++; sum[b] ++;
        int l = lca(a , b);
        sum[l] --;
        sum[st[l][0]] --;
    }
    dfs2(1 , 0);
    cout << ans << endl;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t = 1;
    //std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```

# 2.边差分



