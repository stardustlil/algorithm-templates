## 1.到达角落需要移除障碍物的最小数目

>给你一个下标从 **0** 开始的二维整数数组 `grid` ，数组大小为 `m x n` 。每个单元格都是两个值之一：
>
>- `0` 表示一个 **空** 单元格，
>- `1` 表示一个可以移除的 **障碍物** 。
>
>你可以向上、下、左、右移动，从一个空单元格移动到另一个空单元格。
>
>现在你需要从左上角 `(0, 0)` 移动到右下角 `(m - 1, n - 1)` ，返回需要移除的障碍物的 **最小** 数目。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode.com/uploads/2022/04/06/example1drawio-1.png)
>
>```
>输入：grid = [[0,1,1],[1,1,0],[1,1,0]]
>输出：2
>解释：可以移除位于 (0, 1) 和 (0, 2) 的障碍物来创建从 (0, 0) 到 (2, 2) 的路径。
>可以证明我们至少需要移除两个障碍物，所以返回 2 。
>注意，可能存在其他方式来移除 2 个障碍物，创建出可行的路径。
>```
>
>**示例 2：**
>
>![img](https://assets.leetcode.com/uploads/2022/04/06/example1drawio.png)
>
>```
>输入：grid = [[0,1,0,0,0],[0,1,0,1,0],[0,0,0,1,0]]
>输出：0
>解释：不移除任何障碍物就能从 (0, 0) 到 (2, 4) ，所以返回 0 。
>```
>
> 
>
>**提示：**
>
>- `m == grid.length`
>- `n == grid[i].length`
>- `1 <= m, n <= 105`
>- `2 <= m * n <= 105`
>- `grid[i][j]` 为 `0` **或** `1`
>- `grid[0][0] == grid[m - 1][n - 1] == 0`



```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int  INF = 0x3f3f3f3f;
struct node{
    int x , y;
};
        

class Solution {
public:
    int minimumObstacles(vector<vector<int>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        //init
        vector<vector<int>> g(n, vector<int>(m, INF));

        int d[4][2] = {{1 , 0 } , {-1 , 0} , {0 , 1} , {0 , -1}};

        node start = {0 , 0} , end = {n - 1 , m - 1};    
        deque<node> q;
        q.push_front(start);
        g[0][0] = 0;
        while(!q.empty())
        {
            node u = q.front();
            q.pop_front();
            for(int i = 0 ; i < 4 ; i ++)
            {
                int new_x = u.x + d[i][0] , new_y = u.y + d[i][1];
                if(new_x == n - 1 && new_y == m - 1) return g[u.x][u.y];
                if(new_x >= 0 && new_x < n && new_y >= 0 && new_y < m)
                {
                    if(g[new_x][new_y] > grid[new_x][new_y] + g[u.x][u.y])
                    {
                        g[new_x][new_y] = grid[new_x][new_y] + g[u.x][u.y];
                        if(grid[new_x][new_y] == 0) q.push_front({new_x , new_y});
                        else q.push_back({new_x , new_y});
                    }
                }
            }
        }
        return -1;
    }   
};
```

## 2.使网格图至少有一条有效路径的最小代价

>给你一个 m x n 的网格图 `grid` 。 `grid` 中每个格子都有一个数字，对应着从该格子出发下一步走的方向。 `grid[i][j]` 中的数字可能为以下几种情况：
>
>- **1** ，下一步往右走，也就是你会从 `grid[i][j]` 走到 `grid[i][j + 1]`
>- **2** ，下一步往左走，也就是你会从 `grid[i][j]` 走到 `grid[i][j - 1]`
>- **3** ，下一步往下走，也就是你会从 `grid[i][j]` 走到 `grid[i + 1][j]`
>- **4** ，下一步往上走，也就是你会从 `grid[i][j]` 走到 `grid[i - 1][j]`
>
>注意网格图中可能会有 **无效数字** ，因为它们可能指向 `grid` 以外的区域。
>
>一开始，你会从最左上角的格子 `(0,0)` 出发。我们定义一条 **有效路径** 为从格子 `(0,0)` 出发，每一步都顺着数字对应方向走，最终在最右下角的格子 `(m - 1, n - 1)` 结束的路径。有效路径 **不需要是最短路径** 。
>
>你可以花费 `cost = 1` 的代价修改一个格子中的数字，但每个格子中的数字 **只能修改一次** 。
>
>请你返回让网格图至少有一条有效路径的最小代价。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/02/29/grid1.png)
>
>```
>输入：grid = [[1,1,1,1],[2,2,2,2],[1,1,1,1],[2,2,2,2]]
>输出：3
>解释：你将从点 (0, 0) 出发。
>到达 (3, 3) 的路径为： (0, 0) --> (0, 1) --> (0, 2) --> (0, 3) 花费代价 cost = 1 使方向向下 --> (1, 3) --> (1, 2) --> (1, 1) --> (1, 0) 花费代价 cost = 1 使方向向下 --> (2, 0) --> (2, 1) --> (2, 2) --> (2, 3) 花费代价 cost = 1 使方向向下 --> (3, 3)
>总花费为 cost = 3.
>```
>
>**示例 2：**
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/02/29/grid2.png)
>
>```
>输入：grid = [[1,1,3],[3,2,2],[1,1,4]]
>输出：0
>解释：不修改任何数字你就可以从 (0, 0) 到达 (2, 2) 。
>```
>
>**示例 3：**
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/02/29/grid3.png)
>
>```
>输入：grid = [[1,2],[4,3]]
>输出：1
>```
>
>**示例 4：**
>
>```
>输入：grid = [[2,2,2],[2,2,2]]
>输出：3
>```
>
>**示例 5：**
>
>```
>输入：grid = [[4]]
>输出：0
>```
>
> 
>
>**提示：**
>
>- `m == grid.length`
>- `n == grid[i].length`
>- `1 <= m, n <= 100`

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int INF = 0x3f3f3f3f;

struct node{
    int x , y;
};

int dist[110][110];
int d[4][2] = {{0,1},{0,-1},{1,0},{-1,0}};
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int n = grid.size() ,  m = grid[0].size();
        node start = {0 , 0};
        node end = {n - 1, m - 1};
        memset(dist , INF , sizeof(dist));
        deque<node> q;
        dist[0][0] = 0;
        q.push_front(start);
        while(!q.empty())
        {
            node u = q.front();
            q.pop_front();
            int x = u.x , y = u.y;
            for(int i = 0 ; i < 4 ; i++)
            {
                int new_x = x + d[i][0] , new_y = y + d[i][1];
                if(new_x >= 0 && new_x < n && new_y >= 0 && new_y < m)
                {
                    int w = (grid[x][y] == i + 1) ? 0 : 1; 
                    if(dist[new_x][new_y] > dist[x][y] + w)
                    {
                        dist[new_x][new_y] = dist[x][y] + w;
                        if(w == 0) q.push_front({new_x , new_y});
                        else q.push_back({new_x , new_y});
                    }
                }
            }
        }
        return dist[n - 1][m - 1];
    }
};
```

