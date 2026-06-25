## 思路

* 建图
* 采用spfa判断负环
* 如果没有负环 ， 则有解 ， 解为每个点到虚拟源点的距离。

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 5e3+10, M = 5e3+10, INF = 0x3f3f3f3f;

struct edge{
    int v , w;
};

vector <edge> g[N];

int d[N] , cnt[N];
bool vis[N];

int n , m;

bool spfa(int s)
{
    memset(d , INF , sizeof(d));
    d[s] = 0 , vis[s] = true;

    queue<int > q;
    q.push(s);
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = false;
        for(auto e : g[u])
        {
            int v = e.v , w = e.w;
            if(d[v] > d[u] + w)
            {
                d[v] = d[u] + w;
                cnt[v] = cnt[u] + 1;
                if(cnt[v] >= n + 1) return true;
                if(!vis[v]) q.push(v) ,vis[v] = true;
            }
        }
    }
    return false;
}

int main()
{
    cin >> n >> m;

    for(int i = 1; i <= m; i++)
    {
        int u , v , w;
        cin >> v >> u >> w;
        g[u].push_back({v , w});
    }
    for(int i = 1; i <= n; i++)
    {
        g[0].push_back({i, 0});
    }
    if(spfa(0)) cout << "NO" <<endl;
    else
    {
        for(int i = 1 ; i <= n; i++)
        {
            cout << d[i] << ' ';
        }
    }


    return 0;
}


```

