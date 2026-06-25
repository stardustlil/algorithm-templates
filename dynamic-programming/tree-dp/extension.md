## 1.到达首都的最少油耗

>- 给你一棵 `n` 个节点的树（一个无向、连通、无环图），每个节点表示一个城市，编号从 `0` 到 `n - 1` ，且恰好有 `n - 1` 条路。`0` 是首都。给你一个二维整数数组 `roads` ，其中 `roads[i] = [ai, bi]` ，表示城市 `ai` 和 `bi` 之间有一条 **双向路** 。
>
>  每个城市里有一个代表，他们都要去首都参加一个会议。
>
>  每座城市里有一辆车。给你一个整数 `seats` 表示每辆车里面座位的数目。
>
>  城市里的代表可以选择乘坐所在城市的车，或者乘坐其他城市的车。相邻城市之间一辆车的油耗是一升汽油。
>
>  请你返回到达首都最少需要多少升汽油。
>
>   
>
>  **示例 1：**
>
>  ![img](https://assets.leetcode.com/uploads/2022/09/22/a4c380025e3ff0c379525e96a7d63a3.png)
>
>  ```
>  输入：roads = [[0,1],[0,2],[0,3]], seats = 5
>  输出：3
>  解释：
>  - 代表 1 直接到达首都，消耗 1 升汽油。
>  - 代表 2 直接到达首都，消耗 1 升汽油。
>  - 代表 3 直接到达首都，消耗 1 升汽油。
>  最少消耗 3 升汽油。
>  ```
>
>  **示例 2：**
>
>  ![img](https://assets.leetcode.com/uploads/2022/11/16/2.png)
>
>  ```
>  输入：roads = [[3,1],[3,2],[1,0],[0,4],[0,5],[4,6]], seats = 2
>  输出：7
>  解释：
>  - 代表 2 到达城市 3 ，消耗 1 升汽油。
>  - 代表 2 和代表 3 一起到达城市 1 ，消耗 1 升汽油。
>  - 代表 2 和代表 3 一起到达首都，消耗 1 升汽油。
>  - 代表 1 直接到达首都，消耗 1 升汽油。
>  - 代表 5 直接到达首都，消耗 1 升汽油。
>  - 代表 6 到达城市 4 ，消耗 1 升汽油。
>  - 代表 4 和代表 6 一起到达首都，消耗 1 升汽油。
>  最少消耗 7 升汽油。
>  ```
>
>  **示例 3：**
>
>  ![img](https://assets.leetcode.com/uploads/2022/09/27/efcf7f7be6830b8763639cfd01b690a.png)
>
>  ```
>  输入：roads = [], seats = 1
>  输出：0
>  解释：没有代表需要从别的城市到达首都。
>  ```
>
>   
>
>  **提示：**
>
>  - `1 <= n <= 105`
>  - `roads.length == n - 1`
>  - `roads[i].length == 2`
>  - `0 <= ai, bi < n`
>  - `ai != bi`
>  - `roads` 表示一棵合法的树。
>  - `1 <= seats <= 105`

```cpp
#include <bits/stdc++.h>
typedef long long ll;
using namespace std;

const int N = 1e5+10;

vector <int> g[N];
int siz[N];
ll cost[N];
bool vis[N];
void dfs(int x , int seats)
{
    siz[x] = 1;
    for(auto i : g[x])
    {
        if(!vis[i])
        {
            vis[i] = true;
            dfs(i , seats);
            siz[x] += siz[i];
            cost[x] += cost[i];
            //向下取整
            cost[x] += (siz[i] + seats -1) / seats;
        }
    }
}
long long solve(vector<vector<int>>& roads, int seats)
{
    //清空全局变量
    memset(siz , 0 , sizeof(siz));
    memset(cost , 0 , sizeof(cost));
    memset(vis , false , sizeof(vis));
    for(int i = 0 ; i < N ; i++)
    {
        g[i].clear();
    }
    //建图
    for(auto & i : roads)
    {
        int f = i[0] , to = i[1];
        g[f].push_back(to);
        g[to].push_back(f);
    }
    
    vis[0] = true;
    dfs(0 , seats);
    return cost[0]; 
}

class Solution {
public:
    long long minimumFuelCost(vector<vector<int>>& roads, int seats) {
        return solve(roads ,seats);
    }
};
```

## 2.相邻字符不同的最长路径

>
>
>给你一棵 **树**（即一个连通、无向、无环图），根节点是节点 `0` ，这棵树由编号从 `0` 到 `n - 1` 的 `n` 个节点组成。用下标从 **0** 开始、长度为 `n` 的数组 `parent` 来表示这棵树，其中 `parent[i]` 是节点 `i` 的父节点，由于节点 `0` 是根节点，所以 `parent[0] == -1` 。
>
>另给你一个字符串 `s` ，长度也是 `n` ，其中 `s[i]` 表示分配给节点 `i` 的字符。
>
>请你找出路径上任意一对相邻节点都没有分配到相同字符的 **最长路径** ，并返回该路径的长度。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode.com/uploads/2022/03/25/testingdrawio.png)
>
>```
>输入：parent = [-1,0,0,1,1,2], s = "abacbe"
>输出：3
>解释：任意一对相邻节点字符都不同的最长路径是：0 -> 1 -> 3 。该路径的长度是 3 ，所以返回 3 。
>可以证明不存在满足上述条件且比 3 更长的路径。 
>```
>
>**示例 2：**
>
>![img](https://assets.leetcode.com/uploads/2022/03/25/graph2drawio.png)
>
>```
>输入：parent = [-1,0,0,0], s = "aabc"
>输出：3
>解释：任意一对相邻节点字符都不同的最长路径是：2 -> 0 -> 3 。该路径的长度为 3 ，所以返回 3 。
>```
>
> 
>
>**提示：**
>
>- `n == parent.length == s.length`
>- `1 <= n <= 105`
>- 对所有 `i >= 1` ，`0 <= parent[i] <= n - 1` 均成立
>- `parent[0] == -1`
>- `parent` 表示一棵有效的树
>- `s` 仅由小写英文字母组成

```cpp
#include <bits/stdc++.h>
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;
using namespace std;
const int N = 1e5+10;


vector<vector<int>> g;

struct info{
    int maxlen , maxhlen;
};

info dfs(string& s , int u)
{
    int maxlen = 1 , maxhlen = 1;
    int max1 = 0 , max2 = 0;
    for(int i = 0 ; i < g[u].size() ; i++)
    {
        info ich = dfs(s ,g[u][i]); 
        maxlen = max(maxlen , ich.maxlen);
        if(s[g[u][i]] != s[u] && max1 < ich.maxhlen)
        {
            max2 = max1;
            max1 = ich.maxhlen;
        }else if(s[g[u][i]] != s[u] && max2 < ich.maxhlen)
        {
            max2 = ich.maxhlen;
        }
    }
    maxhlen += max1;
    maxlen = max(maxhlen + max2 , maxlen);
    return {maxlen , maxhlen};
}


int solve(vector<int>& parent, string& s)
{
    int n = parent.size();
    g.resize(n);
    for(int i = 0 ; i < n ; i++) g[i].clear();
    for(int i = 1 ; i < n ; i++)
    {
        g[parent[i]].push_back(i);
    }
    return dfs(s , 0).maxlen;
}


class Solution {
public:
    int longestPath(vector<int>& parent, string s) {
        return solve(parent , s);
    }
};
```

