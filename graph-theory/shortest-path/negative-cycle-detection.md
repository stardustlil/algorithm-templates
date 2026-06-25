## 	

## 利用SPFA结合虚拟点判断是否存在负环

### 注意

添加一个虚拟点后，SPFA判断负环逻辑里面 **cnt[v] >= n + 1** 注意n要加上1因为添加了虚拟点。

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2e3+10 ,  M = 3e3+10  , INF = 0x3f3f3f3f;

struct edge{
    int v , w;
};
vector<edge> g[N];
int d[N] , cnt[N];
bool vis[N];

int n , m;
bool spfa(int s)
{
    memset(d, INF , sizeof(d));
    d[s] = 0; vis[s] = true;

    queue<int > q;
    q.push(s);
    while(!q.empty())
    {
        int u = q.front(); q.pop();
        vis[u] = false;
        for(auto e : g[u])
        {
            int v = e.v , w = e.w;
            if(d[v] > d[u] + w)
            {
                d[v] = d[u] + w;
                cnt[v] = cnt[u] + 1;
                if(cnt[v] >= n + 1) return true;
                if(!vis[v]) q.push(v), vis[v] = true;
            }
        }
    }
    return false;
}


void solve()
{
    cin >> n >> m;
    for(int i = 1; i <= m ; i++)
    {
        int x , y , w; cin >> x >> y >> w;
        if(w >= 0)
        {
            g[x].push_back({y , w});
            g[y].push_back({x , w});
        }else g[x].push_back({y , w});
    }

    for(int i = 1; i <= n; i++)
    {
        g[0].push_back({ i , 0});
    }

    if(spfa(0)) cout << "YES" <<endl;
    else cout << "NO" <<endl;
    memset(cnt , 0 , sizeof(cnt));
    memset(vis , false , sizeof(vis));
    for(int i = 0; i <= n; i++)g[i].clear();

}



int main()
{
    int t ;
    cin >>  t;
    while(t --) solve();
    return  0;
}

```

