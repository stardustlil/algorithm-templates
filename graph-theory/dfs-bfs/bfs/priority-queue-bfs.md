## 1.二维接雨水

>给你一个 `m x n` 的矩阵，其中的值均为非负整数，代表二维高度图每个单元的高度，请计算图中形状最多能接多少体积的雨水。
>
> 
>
>**示例 1:**
>
>![img](https://assets.leetcode.com/uploads/2021/04/08/trap1-3d.jpg)
>
>```
>输入: heightMap = [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]
>输出: 4
>解释: 下雨后，雨水将会被上图蓝色的方块中。总的接雨水量为1+2+1=4。
>```
>
>**示例 2:**
>
>![img](https://assets.leetcode.com/uploads/2021/04/08/trap2-3d.jpg)
>
>```
>输入: heightMap = [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]
>输出: 10
>```
>
> 
>
>**提示:**
>
>- `m == heightMap.length`
>- `n == heightMap[i].length`
>- `1 <= m, n <= 200`
>- `0 <= heightMap[i][j] <= 2 * 104`
>
>

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;


struct node{
    int x , y , z;
    bool operator < (const node & other) const{ return z > other.z;};
};

bool vis[210][210];

class Solution {
public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        memset(vis , 0 , sizeof(vis));
        int n = heightMap.size() , m = heightMap[0].size() ;
        priority_queue<node>q;
        for(int i = 0 ; i < n ; i++)
        {
            vis[i][0] = vis[i][m - 1] = true;
            q.push({i , 0 , heightMap[i][0]});
            q.push({i , m - 1 , heightMap[i][m - 1]});
        }
        for(int j = 1 ; j < m- 1 ; j ++)
        {
            vis[0][j] = vis[n - 1][j] = true;
            q.push({0 , j , heightMap[0][j]});
            q.push({n - 1, j , heightMap[n - 1][j]});
        }
        int ans = 0;
        int d[4][2] = {{1,0},{0,1},{-1,0},{0,-1}};
        while(!q.empty())
        {
            node u = q.top();
            q.pop();
            int x = u.x , y = u.y;
            for(int i = 0 ; i < 4 ; i++)
            {
                int new_x = x + d[i][0] , new_y = y + d[i][1];
                if(new_x >= 0 && new_x < n && new_y >= 0 && new_y < m)
                {
                    if(!vis[new_x][new_y])
                    {
                        int new_z = max(heightMap[new_x][new_y] , u.z);
                        ans += new_z - heightMap[new_x][new_y];
                        q.push({new_x , new_y , new_z});
                        vis[new_x][new_y] = true;
                    }
                }
            }
        }
        return ans;
    }

};
```

