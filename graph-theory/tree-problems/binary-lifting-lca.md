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

vector<int>g[N];
int n , m , s , st[N][20]; 
int deep[N];

void dfs(int u , int fa)
{
    deep[u] = deep[fa] + 1;
    st[u][0] = fa;
    for(int v : g[u])
    {
        if(v != fa)
        {
            dfs(v , u);
        }
    }
}

int lca(int a , int b)
{
    if(deep[a] < deep[b])swap(a , b);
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

void solve() {
    cin >> n >> m >> s;
    for(int i = 1 ; i < n ; i ++)
    {
        int u , v;  cin >>  u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    dfs(s , 0);
    for(int i = 1 ; i <= 19 ; i ++)
    {
        for(int u = 1 ; u <= n ; u ++)
        {
            st[u][i] = st[st[u][i - 1]][i - 1];
        }
    }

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

