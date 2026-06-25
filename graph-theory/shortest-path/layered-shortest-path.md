##  1.bfs分层最短路

### 获取所有钥匙的最短路径

给定一个二维网格 `grid` ，其中：

- '.' 代表一个空房间
- '#' 代表一堵墙
- '@' 是起点
- 小写字母代表钥匙
- 大写字母代表锁

我们从起点开始出发，一次移动是指向四个基本方向之一行走一个单位空间。我们不能在网格外面行走，也无法穿过一堵墙。如果途经一个钥匙，我们就把它捡起来。除非我们手里有对应的钥匙，否则无法通过锁。

假设 k 为 钥匙/锁 的个数，且满足 `1 <= k <= 6`，字母表中的前 `k` 个字母在网格中都有自己对应的一个小写和一个大写字母。换言之，每个锁有唯一对应的钥匙，每个钥匙也有唯一对应的锁。另外，代表钥匙和锁的字母互为大小写并按字母顺序排列。

返回获取所有钥匙所需要的移动的最少次数。如果无法获取所有钥匙，返回 `-1` 。

 

**示例 1：**

![img](https://assets.leetcode.com/uploads/2021/07/23/lc-keys2.jpg)

```
输入：grid = ["@.a..","###.#","b.A.B"]
输出：8
解释：目标是获得所有钥匙，而不是打开所有锁。
```

**示例 2：**

![img](https://assets.leetcode.com/uploads/2021/07/23/lc-key2.jpg)

```
输入：grid = ["@..aA","..B#.","....b"]
输出：6
```

**示例 3:**

![img](https://assets.leetcode.com/uploads/2021/07/23/lc-keys3.jpg)

```
输入: grid = ["@Aa"]
输出: -1
```

 

**提示：**

- `m == grid.length`
- `n == grid[i].length`
- `1 <= m, n <= 30`
- `grid[i][j]` 只含有 `'.'`, `'#'`, `'@'`, `'a'-``'f``'` 以及 `'A'-'F'`
- 钥匙的数目范围是 `[1, 6]` 
- 每个钥匙都对应一个 **不同** 的字母
- 每个钥匙正好打开一个对应的锁

```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 31 , K = 6;

struct node
{
    int x , y , s , step;
};
int mov[4][2] = {{0 , 1} , {1 , 0} , {0 , -1} , {-1 , 0}};

int t = -1 , h = 0;
node qe[N * N * (1 << K)];

class Solution {
    public:
        int shortestPathAllKeys(vector<string>& g) {
            t = -1 , h = 0;
            memset(qe , 0 , sizeof(qe));
            vector<vector<vector<bool>>>vis(N , vector<vector<bool>>(N , vector<bool>(1 << K , false)));
            int n = g.size() , m = g[0].size();
            int keys = 0;
            node start;
            for(int i = 0 ; i < n ; i ++)
            {
                for(int j = 0 ; j < m ; j ++)
                {
                    if(g[i][j] == '@') start = {i , j , 0 , 0};
                    else if(islower(g[i][j])) keys ++;
                }
            }
            int aim = (1 << keys) - 1;
            qe[++t] = start;
            vis[start.x][start.y][0] = 1;
            while(h <= t)
            {
                node u = qe[h];
                h ++;
                for(int i = 0 ; i < 4 ; i ++)
                {
                    int nx = u.x + mov[i][0] , ny = u.y + mov[i][1];
                    int ns = u.s;
                    if(ns == aim) return u.step;
                    if(nx < 0 || ny < 0 || nx >= n || ny >= m) continue;
                    char c = g[nx][ny];
                    if(c == '#') continue;
                    if(isupper(c) && !(ns & (1 << (c - 'A')))) continue;
                    if(islower(c))
                    {
                        ns |= 1 << (c - 'a');
                    }
                    if(!vis[nx][ny][ns])
                    {
                        qe[++t] = {nx , ny , ns , u.step + 1};
                        vis[nx][ny][ns] = true;
                    }
                }
            }   
            return -1;
        }
    };
```

## 2.dijkstra分层图最短路

**atcoder ABC **

**E - Flip Edge [题解](https://atcoder.jp/contests/abc395/tasks/abc395_e/editorial)**![img](https://img.atcoder.jp/assets/top/img/flag-lang/ja.png) / ![img](https://img.atcoder.jp/assets/top/img/flag-lang/en.png)

------

Time Limit: 2 sec / Memory Limit: 1024 MB

Score : 425425 points

****

### 1.Problem Statement

You are given a directed graph with N*N* vertices and M*M* edges. The i*i*-th edge (1≤i≤M)(1≤*i*≤*M*) is a directed edge from vertex ui*u**i* to vertex vi*v**i*.

Initially, you are at vertex 11. You want to repeat the following operations until you reach vertex N*N*:

- Perform one of the two operations below:
  - Move along a directed edge from your current vertex. This incurs a cost of 11. More precisely, if you are at vertex v*v*, choose a vertex u*u* such that there is a directed edge from v*v* to u*u*, and move to vertex u*u*.
  - Reverse the direction of all edges. This incurs a cost of X*X*. More precisely, if and only if there was a directed edge from v*v* to u*u* immediately before this operation, there is a directed edge from u*u* to v*v* immediately after this operation.

It is guaranteed that, for the given graph, you can reach vertex N*N* from vertex 11 by repeating these operations.

Find the minimum total cost required to reach vertex N*N*.

```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;
const int N = 2e5+10;

int n , m , x;
vector<int>g[2][N];

i64 dist[2][N];

struct node
{
    int u , s;
    i64 d;
    bool operator < (const node & other)const{return d > other.d;};
};

void solve() {
    cin >> n >> m >> x;
    while(m --)
    {
        int u, v;   cin >> u >> v;
        g[0][u].push_back(v);
        g[1][v].push_back(u);
    }
    memset(dist , 0x3f , sizeof(dist));
    dist[0][1] = 0;
    priority_queue<node>q;
    q.push({1 , 0 , 0});
    while(!q.empty())
    {
        node c = q.top();
        q.pop();
        if(c.u == n) 
        {
            cout << c.d << '\n';
            return;
        }
        if(c.d > dist[c.s][c.u]) continue;

        //不翻转边
        for(auto go : g[c.s][c.u])
        {
            i64 nd = c.d + 1;
            if(nd < dist[c.s][go]) 
            {
                dist[c.s][go] = nd;
                q.push({go , c.s , nd});
            }
        }
        //翻转所有边
        int ns = !c.s;
        i64 nd = c.d + x;
        if(nd < dist[ns][c.u])
        {
            dist[ns][c.u] = nd;
            q.push({c.u , ns , nd});
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t = 1;
    // std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

```

### 2.电动车游城市

>小明的电动车电量充满时可行驶距离为 `cnt`，每行驶 1 单位距离消耗 1 单位电量，且花费 1 单位时间。小明想选择电动车作为代步工具。地图上共有 N 个景点，景点编号为 0 ~ N-1。他将地图信息以 `[城市 A 编号,城市 B 编号,两城市间距离]` 格式整理在在二维数组 `paths`，表示城市 A、B 间存在双向通路。初始状态，电动车电量为 0。每个城市都设有充电桩，`charge[i]` 表示第 i 个城市每充 1 单位电量需要花费的单位时间。请返回小明最少需要花费多少单位时间从起点城市 `start` 抵达终点城市 `end`。
>
>**示例 1：**
>
>```
>输入：paths = [[1,3,3],[3,2,1],[2,1,3],[0,1,4],[3,0,5]], cnt = 6, start = 1, end = 0, charge = [2,10,4,1]
>输出：43
>解释：最佳路线为：1->3->0。 在城市 1 仅充 3 单位电至城市 3，然后在城市 3 充 5 单位电，行驶至城市 0。 充电用时共 3*10 + 5*1= 35 行驶用时 3 + 5 = 8，此时总用时最短 43。
>```
>
>![image.png](https://pic.leetcode-cn.com/1616125304-mzVxIV-image.png)
>
>**示例 2：**
>
>```
>输入：paths = [[0,4,2],[4,3,5],[3,0,5],[0,1,5],[3,2,4],[1,2,8]], cnt = 8, start = 0, end = 2, charge = [4,1,1,3,2]
>输出：38
>解释：最佳路线为：0->4->3->2。 城市 0 充电 2 单位，行驶至城市 4 充电 8 单位，行驶至城市 3 充电 1 单位，最终行驶至城市 2。 充电用时 4*2+2*8+3*1 = 27 行驶用时 2+5+4 = 11，总用时最短 38。
>```
>
>**提示：**
>
>- `1 <= paths.length <= 200`
>- `paths[i].length == 3`
>- `2 <= charge.length == n <= 100`
>- `0 <= path[i][0],path[i][1],start,end < n`
>- `1 <= cnt <= 100`
>- `1 <= path[i][2] <= cnt`
>- `1 <= charge[i] <= 100`
>- 题目保证所有城市相互可以到达

```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;
const int INF = 0x3f3f3f3f;
const int N = 105;
struct edge
{
    int v , w;
};

struct node
{
    int u , d , s;
    bool operator < (const node& o)const{return d > o.d;};
};
class Solution {
    public:
        int electricCarPlan(vector<vector<int>>& paths, int cnt, int start, int end, vector<int>& charge) {
            vector<edge>g[N];
            int n = 0;
            for(auto &v : paths)
            {
                g[v[0]].push_back({v[1] , v[2]});   
                g[v[1]].push_back({v[0] , v[2]});   
                n = max({v[0] , v[1] , n});
            }
            priority_queue<node>q;
            vector<vector<int>>dist(n + 1, vector<int>(cnt + 1 , INF));
            node st = {start , 0 , 0};
            dist[start][0] = 0;
            q.push(st);
            while(!q.empty())
            {
                node curr = q.top();
                q.pop();
                int nu = curr.u , nd = curr.d , ns = curr.s;
                if(nu == end) return nd;
                if(nd > dist[nu][ns])continue;
                
                for(int i = 1 ; i + ns <= cnt ; i ++)
                {
                    int newd = nd + i * charge[nu];
                    int news = ns + i;
                    if(newd < dist[nu][news]) 
                    {
                        dist[nu][news] = newd;
                        q.push({nu , newd , news});
                    }
                }

                for(auto &[v , w] : g[nu])
                {
                    int newd = nd + w;
                    int news = ns - w;
                    if(news < 0) continue;
                    if(newd < dist[v][news])
                    {
                        dist[v][news] = newd;
                        q.push({v , newd , news});
                    }
                }
            }
            return -1;
        }
    };
```

### 3.飞行路线

># P4568 [JLOI2011] 飞行路线
>
>## 题目描述
>
>Alice 和 Bob 现在要乘飞机旅行，他们选择了一家相对便宜的航空公司。该航空公司一共在 $n$ 个城市设有业务，设这些城市分别标记为 $0$ 到 $n-1$，一共有 $m$ 种航线，每种航线连接两个城市，并且航线有一定的价格。
>
>Alice 和 Bob 现在要从一个城市沿着航线到达另一个城市，途中可以进行转机。航空公司对他们这次旅行也推出优惠，他们可以免费在最多 $k$ 种航线上搭乘飞机。那么 Alice 和 Bob 这次出行最少花费多少？
>
>## 输入格式
>
>第一行三个整数 $n,m,k$，分别表示城市数，航线数和免费乘坐次数。
>
>接下来一行两个整数 $s,t$，分别表示他们出行的起点城市编号和终点城市编号。
>
>接下来 $m$ 行，每行三个整数 $a,b,c$，表示存在一种航线，能从城市 $a$ 到达城市 $b$，或从城市 $b$ 到达城市 $a$，价格为 $c$。
>
>## 输出格式
>
>输出一行一个整数，为最少花费。
>
>## 输入输出样例 #1
>
>### 输入 #1
>
>```
>5 6 1
>0 4
>0 1 5
>1 2 5
>2 3 5
>3 4 5
>2 3 3
>0 2 100
>```
>
>### 输出 #1
>
>```
>8
>```
>
>## 说明/提示
>
>#### 数据规模与约定
>
>对于 $30\%$ 的数据，$2 \le n \le 50$，$1 \le m \le 300$，$k=0$。
>
>对于 $50\%$ 的数据，$2 \le n \le 600$，$1 \le m \le 6\times10^3$，$0 \le k \le 1$。
>
>对于 $100\%$ 的数据，$2 \le n \le 10^4$，$1 \le m \le 5\times 10^4$，$0 \le k \le 10$，$0\le s,t,a,b < n$，$a\ne b$，$0\le c\le 10^3$。
>
>另外存在一组 hack 数据。
>
>

```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 1e4 + 10 , M = 5e4 + 10 , INF = 0x3f , K = 11;

int n , m , k , s , e;

struct edge
{
    int v , w;
};
vector<edge>g[N];

struct node
{
    int u , st , dis; 
    bool  operator < (const node & o)const{return dis > o.dis;};
};
int dist[N][K];
void solve() {
    cin >> n >> m >> k >> s >> e;
    for(int i = 0 ; i < m ; i ++)
    {
        int u, v , w; cin >> u >> v >> w;
        g[u].push_back({v , w});
        g[v].push_back({u , w});
    }
    memset(dist , INF , sizeof(dist));
    node start = {s , k , 0};
    priority_queue<node>q;
    q.push(start);
    dist[s][k] = 0;
    while(!q.empty())
    {
        node curr = q.top();
        q.pop();
        int u = curr.u , st = curr.st , dis = curr.dis;
        if(u == e)
        {
            cout << dis << '\n';
            return;
        }
        if(dis > dist[u][st]) continue;
        
        for(auto &[v , w] : g[u])
        {
            if(st)
            {
                if(dis < dist[v][st - 1])
                {
                    q.push({v , st - 1 , dis});
                    dist[v][st - 1] = dis;
                }
            }
            if(dis + w < dist[v][st])
            {
                q.push({v , st , dis + w});
                dist[v][st] = dis + w;
            }
        }
    }
    cout << -1 << '\n';
} 

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t = 1;
    // std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```

