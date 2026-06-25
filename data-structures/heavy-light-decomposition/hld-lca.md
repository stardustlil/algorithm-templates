```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 5e5+10;

vector<int>g[N];
int fa[N] , siz[N] , dep[N] , son[N] , top[N];

void dfs1(int u , int f){
    siz[u] = 1, dep[u] = dep[f] + 1, fa[u] = f;
    for(int v : g[u]){
    	if(v == f) continue;
        dfs1(v , u);
        siz[u] += siz[v];
        if(siz[son[u]] < siz[v]) son[u] = v;
    }
}

void dfs2(int u , int t){
	top[u] = t;
    if(son[u]) dfs2(son[u],t);
    for(int v : g[u]){
        if(v == fa[u] || v == son[u]) continue;
        dfs2(v , v);
    }
}


int lca(int u , int v){
    while(top[u] != top[v]){
        if(dep[top[u]] < dep[top[v]]) swap(u , v);
        u = fa[top[u]];
    }
    return dep[u]<dep[v]?u:v;
}

int n , m , s;
void solve(){
    cin >> n >> m >> s;
    for(int i = 1 ; i < n ; i ++){
        int u , v;	cin >> u >> v;
        g[u].push_back(v) , g[v].push_back(u);
    }
    dfs1(s , 0) , dfs2(s , s);
   	while(m --){
        int u , v;	cin >> u >> v;
        cout << lca(u , v) << '\n';
    }
    
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}
```

