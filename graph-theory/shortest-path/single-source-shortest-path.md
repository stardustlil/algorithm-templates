# 1.正数边权最短路

## 1.1朴素Dijkstra算法 

复杂度：$O(n^2)$

### 步骤

* 初始化距离：dis[1] = 0, dis[i] = $+\infty$
* 确定集合 $s$ : 所有已经确定最短距离的点。
* 找到不在 $s$ 中的的距离最近的点 $t$，把 $t$ 加入集合 $s$ 中 ， 用 $ t $ 更新其他所有点的距离。 

	### 模板

```cpp
//稠密图用邻接矩阵存
#include <bits/stdc++.h>

using namespace std;

const int N = 5510;

int n , m;
int g[N][N];
int d[N];  //存最短距离
bool vis[N]; //标记最短路是否已经确定

int dijkstra()
{
    //init
    memset(d, 0x3f , sizeof(d));
    d[1] = 0;
    
    for(int i = 0 ; i < n; i ++)
    {
        int t = -1;
        for(int j = 1; j <= n; j ++)
            if(!vis[j] && (t == -1 || d[t] > d[j])) 
                t = j;
        vis[t] = true;
        
        for(int j = 1; j <= n ; j++)
       		d[j] = min(d[j] , d[t] + )
    }
}

int main()
{
    cin >> n >> m;
    memset(g , 0x3f , sizeof(g));
    while( m --)
    {
        int a , b , c; cin >> a >> b >> c;
        g[a][b] = min(g[a][b] , c);
    }
}
```



## 1.2堆优化的Dijkstra算法

复杂度：$O(m\log{n})$

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 510 , M = 1e5+10 , INF = 0x3f3f3f3f;

int n , m;

struct edge{
    int v ,  w;
};

struct node{
    int u , dis;
    bool operator < (const node & a) const{return a.dis < dis;};
};
	
int d[N];
bool vis[N];
vector<edge> g[N];

void Dijkstra(int s)
{
    memset(d, INF , sizeof(d));
    d[s] = 0;
    priority_queue<node> q;
    q.push({s , d[s]});
    while(!q.empty())
    {
        node t = q.top();
        q.pop();
        if(vis[t.u]) continue;
        vis[t.u] = true;
        for(int i = 0; i < g[t.u].size(); i++)
        {
            edge y = g[t.u][i];
            if(vis[y.v]) continue;
            if(d[y.v] > d[t.u] + y.w)
            {
                d[y.v] = d[t.u] + y.w;
                q.push({y.v , d[y.v]});
            }
        }
        
    }
}


int main()
{
    cin >> n >> m;
    for(int i  = 1; i <= n; i++)
    {
        int u , v , w;cin >> u >> v >> w;
        g[u].push_back({v , w});
    }

    Dijkstra(1);

    if(d[n] != INF) cout << d[n] << endl;
    else cout << -1 << endl;

    return 0;
}
```



# 2.存在负边权

## 2.1 Bellman-Ford  

复杂度：$O(n*m)$

作用：

1. 计算最短路径。
2. 判断从某个点出发是否有负环。

* 每一轮遍历每条边，尝试进行松弛操作。
* 当某一轮不再有松弛操作时，算法停止。
* 迭代k次：表示从原点走过不超过k条边的最短距离。

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 110, M = 10010 , INF = 0x3f3f3f3f;

struct edge{
    int v , w;
}
vector <edge> g[N];
int  d[N];

bool bellmanford(int s)
{
    memset(d , INF , sizeof(d));
	bool flag;
    for(int i = 1; i <= n; i++)
    {
        flag = false;
        for(int u = 1; u <= n; u++)
        {
            if(d[u] == INF) continue;
            for(auto ed : e[u])
            {
                int v = ed.v , w = ed.w;
                if(d[v] > d[u] + w)
                {
                    d[v] = d[u] + w;
                    flag = true;
                }
            }
        }
    	if(!flag) break;
    }
    return flag; 
}


```



## 2.2 SPFA 

复杂度：一般$O(m)$ ,最坏：$O(n *m)$

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 223+10 , M = 3e3+10 , INF = 0x3f3f3f3f;

struct edge{
    int to , w;
};
vector <edge> g[N];
bool vis[N];
int d[N];
int cnt[N];

bool spfa(int s)
{
    memset(d , INF , sizeof(d));
    d[s] = 0 , vis[s] = true;
    queue<int> q; 
    q.push(s);
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = false;
        for(auto e : g[u])
        {
            int to = e.to , w = e.w;
            if(d[to] > d[u] + w)
            {
                d[to] = d[u] + w;
                cnt[to] = cnt[u] + 1;
                if(cnt[to] >= n) return true;
            	if(!vis[to]) 
                {
                    q.push(to);
                	vis[to] = true;
                }
            }
        }
        return false;
    }   
}
```



 
