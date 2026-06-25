# 树上倍增求LCA

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;

const int N = 5e5+10;
int n , m  , s;
vector<int>g[N];
int st[N][20];
int dep[N];

void dfs(int u , int fa)
{
    dep[u] = dep[fa] + 1;
    st[u][0] = fa;
    for(int i = 1; i <= 19 ; i ++)
    {
        st[u][i] = st[st[u][i - 1]][i - 1];
    }
    for(int v : g[u])
    {
        if(v != fa) dfs(v , u);
    }
}

int lca(int u , int v)
{
    if(dep[u] < dep[v])swap(u , v);
    for(int i = 19; i >= 0 ; i --)
    {
        if(dep[st[u][i]] >= dep[v]) u = st[u][i];
    }
    if(u == v) return u;
    for(int i = 19 ; i >= 0 ; i --)
    {
        if(st[u][i] != st[v][i]) 
        {
            u = st[u][i];
            v = st[v][i];
        }
    }
    return st[u][0];
}

void solve() {
    cin >> n >> m >> s;
    for(int i = 1; i < n ; i ++)
    {
        int u , v;  cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(s , 0);
    while(m --)
    {
        int a , b;  cin >> a >> b;
        cout << lca(a , b) << endl;
    }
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

