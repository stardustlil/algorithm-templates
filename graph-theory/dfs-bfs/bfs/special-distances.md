>
>
># [COCI2014-2015#5] JABUKE
>
>## 题目描述
>
>给你一个 $n \times m$ 的矩阵，其中苹果树用 `x` 表示，空地用 `.` 表示。
>
>有 $g$ 年，每年都会从天而降一个苹果，落在坐标 $(x_i,y_i)$ 上，要求出**这个苹果离最近一棵苹果树的距离的平方**。当然，一年后这个苹果会长成新的一颗苹果树，并参与一年后落下的那个苹果的计算。
>
>## 输入格式
>
>第一行两个正整数 $n,m$，表示矩阵的长，宽。
>
>接下来 $n$ 行，每行 $m$ 个字符，字符仅含 `x` 和 `.`，表示该矩阵。
>
>接下来一个正整数 $g$，表示年份。
>
>接下来 $g$ 行每行两个正整数 $x_i,y_i$，表示每年苹果下落的位置。
>
>## 输出格式
>
>一共 $g$ 行，每行一个整数，表示每个苹果下落时离最近一棵苹果树的距离的平方。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>3 3
>x..
>...
>...
>3
>1 3
>1 1
>3 2
>```
>
>### 样例输出 #1
>
>```
>4
>0
>5
>```
>
>## 样例 #2
>
>### 样例输入 #2
>
>```
>5 5
>..x..
>....x
>.....
>.....
>.....
>4
>3 1
>5 3
>4 5
>3 5
>```
>
>### 样例输出 #2
>
>```
>8
>8
>4
>1
>```
>
>## 提示
>
>对于 $30\%$ 的数据，$1 \leq g \leq 500$。
>
>对于 $100\%$ 的数据，$1\leq n,m \leq 500,1 \leq g \leq 10^5$，保证初始矩阵至少包含一棵苹果树。
>
>距离计算公式：$d((x_1,y_1),(x_2,y_2))=\sqrt{(x_1-x_2)^2+(y_1-y_2)^2}$。
>
>译自 [COCI 2014/2015 CONTEST #5](https://hsin.hr/coci/archive/2014_2015/contest5_tasks.pdf)。

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int N = 510 , G = 1e5 + 10 , INF = 0x3f3f3f3f;

char gra[N][N];
struct pos
{
    int x , y;
};

bool vis[N][N];
int n , m; 
int mov[4][2] = {{1 , 0} , {0 , 1} ,{-1 , 0} , {0 , -1}};

int f(int x1 , int x2 ,int y1 ,int y2)
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}
int bfs(int x , int y)
{
    memset(vis , false , sizeof(vis));
    int ans = INF;
    queue<pos> q;
    q.push({x , y});
    vis[x][y] = true;
    while(!q.empty())
    {
        pos p = q.front();
        q.pop();
        int x1 = p.x , y1 = p.y;
        if(f(x1 , x , y1 , y) > ans) continue;
        for(int i = 0 ; i < 4 ; i ++)
        {
            int n_x = x1 + mov[i][0] , n_y = y1 + mov[i][1];
             if (n_x >= 0 && n_x < n && n_y >= 0 && n_y < m && !vis[n_x][n_y]) {
                int dis = f(x, n_x, y, n_y);  // 从起点 (x, y) 到 (n_x, n_y) 的距离平方
                if(dis >= ans) continue;
                if (gra[n_x][n_y] == 'x') ans = dis;
                else {
                    vis[n_x][n_y] = true;
                    q.push({n_x, n_y});
                }
            }
        }
    }
    return ans;
}

void solve()
{
    cin >> n >> m;
    int g;
    for(int i = 0 ; i < n ; i ++) cin >> gra[i];
    cin >> g;

    for(int i = 1 ; i <= g ; i ++)
    {
        int a , b;
        cin >> a >> b;
        a-- , b --;
        if(gra[a][b] == 'x') cout << 0 <<'\n';
        else 
        {
            cout << bfs(a , b) <<'\n';
            gra[a][b] = 'x';
        }
    }
    
    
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

