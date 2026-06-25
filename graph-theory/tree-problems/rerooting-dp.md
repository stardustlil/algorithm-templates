>https://atcoder.jp/contests/abc348/tasks/abc348_e
>
>```cpp
>#include <bits/stdc++.h>
>#define endl '\n'
>#define int long long
>using i64 = long long;
>using u64 = unsigned long long;
>using u32 = unsigned;
>using u128 = unsigned __int128;
>using i128 = __int128;
>using namespace std;
>const int N = 5e5+10;
>
>int n , a[N] , sum[N] , dp[N];
>vector<int>g[N];
>
>//预处理
>void dfs(int u , int fa , int dept)
>{
>    dp[1] += dept * a[u];
>    sum[u] = a[u];
>	for(int v :g[u])
>    {
>		if(v == fa) continue;
>        dfs(v , u , dept + 1);
>        sum[u] += sum[v];
>    }
>}
>
>void dfs2(int u , int fa)
>{
>	for(int v : g[u])
>    {
>		if(v == fa) continue;
>        dp[v] = dp[u] - 2 * sum[v] + sum[1];
>      	dfs2(v , u);
>    }
>}
>
>void solve() {
> 	cin >>n;
>    for(int i = 1 ; i < n ; i ++) 
>    {
>		int u , v;	cin >>u >> v;
>        g[u].push_back(v);
>        g[v].push_back(u);
>    }
>    for(int i = 1; i <= n ; i ++) cin >> a[i];
>    dfs(1 , 0 , 0);
>    dfs2(1 , 0);
>    int ans = LLONG_MAX;
>    for(int i = 1 ; i <= n ; i ++)
>    {
>		ans = min(ans , dp[i]);
>    }
>    cout << ans << endl;
>}
>
>signed main() {
>    std::ios::sync_with_stdio(false);
>    std::cin.tie(nullptr);
>    int t = 1;
>    //std::cin >> t;
>    while (t--) {
>        solve();
>    }
>    return 0;
>}
>```
>

## 换根dp好题

>
>
># CF708C Centroids
>
>## 题目描述
>
>Tree is a connected acyclic graph. Suppose you are given a tree consisting of $ n $ vertices. The vertex of this tree is called centroid if the size of each connected component that appears if this vertex is removed from the tree doesn't exceed ![](https://cdn.luogu.com.cn/upload/vjudge_pic/CF708C/666f6519688863e0a36337875170dd12050e1c31.png).
>
>You are given a tree of size $ n $ and can perform no more than one edge replacement. Edge replacement is the operation of removing one edge from the tree (without deleting incident vertices) and inserting one new edge (without adding new vertices) in such a way that the graph remains a tree. For each vertex you have to determine if it's possible to make it centroid by performing no more than one edge replacement.
>
>## 输入格式
>
>The first line of the input contains an integer $ n $ ( $ 2<=n<=400000 $ ) — the number of vertices in the tree. Each of the next $ n-1 $ lines contains a pair of vertex indices $ u_{i} $ and $ v_{i} $ ( $ 1<=u_{i},v_{i}<=n $ ) — endpoints of the corresponding edge.
>
>## 输出格式
>
>Print $ n $ integers. The $ i $ -th of them should be equal to $ 1 $ if the $ i $ -th vertex can be made centroid by replacing no more than one edge, and should be equal to $ 0 $ otherwise.
>
>## 输入输出样例 #1
>
>### 输入 #1
>
>```
>3
>1 2
>2 3
>```
>
>### 输出 #1
>
>```
>1 1 1
>```
>
>## 输入输出样例 #2
>
>### 输入 #2
>
>```
>5
>1 2
>1 3
>1 4
>1 5
>```
>
>### 输出 #2
>
>```
>1 0 0 0 0
>```
>
>## 说明/提示
>
>In the first sample each vertex can be made a centroid. For example, in order to turn vertex $ 1 $ to centroid one have to replace the edge $ (2,3) $ with the edge $ (1,3) $ .

**思路：**

​	1.判断一个节点是否是重心：把一个节点分为外部和子树内部，从较大的部分剪掉 <= n / 2的最大子树，如果该子树剩下的部分 <= n / 2 ,则该节点合法。

​	2.预处理信息： **sz[u]**：以u为根的子树大小。

​			           **mx[u]**：记录u子树的最大儿子。

​				   **mx2[u]**：记录u子树的次大儿子。	

​				   **f[u]**：记录u子树内 <= n / 2的最大子树的大小。

​				   **g[u]**：记录u子树外 <= n / 2 的最大子树的大小。	

```cpp
void dfs1(int u , int fa)
{
    sz[u] = 1;
	for(int v : g[u])
    {
		if(v == fa) continue;
        dfs(v , u);
        sz[u] += sz[v];
        if(sz[mx[u]] < sz[v]) mx2[u] = mx[u],mx[u] = v;
        else if(sz[mx2[u]] < sz[v]) mx2[u] = v;
        f[u] = max(f[u] , f[v]);
    }
    if(sz[u] <= n / 2) f[u] = sz[u];
}
```

**h[u]:**记录u子树外 <= n / 2的最大子树的大小。

	1. 若v子树外的大小 <= n / 2 ，h[v] = n - sz[v];  
 	2. 否则，说明最大子树在u子树以外的部分，或者在u子树的最大子树或次大子树内。
     1. 如果v不是u的最大儿子，则从h[u]和f[mx[u]]中选。
     2. 如果v是u的最大儿子，则从h[u]和f[mx2[u]]中选.

**由此递推出了f[u] (u的子树内 <= n / 2的最大子树的大小) ， h[u]（u的子树外的最大<= n / 2的大小）**

```cpp
void dfs2(int u , int fa)
{
    for(int v : g[u])
    {
		if(v == fa) continue;
        if(n - sz[v] <= n / 2) h[v] = n - sz[v];
        else if(v != mx[u]) h[v] = max(h[u] , f[mx[u]]);
        else h[v] = max(h[u] , f[mx2[u]]);
        dfs2(v , u);
    }
    if(sz[u] > n / 2)//若子树大小 > n / 2，必须在子树内找到
    {
        ans[u] = (sz[mx[u]] - f[mx[u]] <= n / 2);
    }else
    {
        ans[u] = (n - sz[u] - g[u] <= n / 2);
    }
}
```

