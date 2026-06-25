1.尝试递归

```cpp
#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        return dfs(grid.size()-1 , grid[0].size()-1 , grid);
    }

    //dfs(i , j) 0,0 到i j 的最小路径和
    int mem[210][210];
    int dfs(int i , int j , vector<vector<int>>& g)
    {
        if(mem[i][j]) return mem[i][j];
        if(i == 0 && j == 0) return g[0][0];
        int up = 0x3f3f3f3f;
        int left = 0x3f3f3f3f;
        if(i > 0) up = dfs(i-1 , j , g);
        if(j > 0) left = dfs(i , j-1 , g);
        mem[i][j] = g[i][j] + min(up , left);
        return  g[i][j] + min(up , left);
    }
};



```



递推

```cpp

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        return f(grid);
    }

  	//dp[i][j]  从0 ，0 到 i， j 的最短路径
    int dp[210][210];
    
    int f(vector<vector<int>>& grid )
    {
        int n = grid.size();
        int m = grid[0].size();
        //init 
        for(int i = 0 ; i < n ; i++)
        {
            for(int j = 0 ; j < m ; j++)
            {
                 if(i == 0 && j == 0)
                 {
                    dp[i][j] = grid[i][j];
                    continue;
                 }
         		if(i == 0 && j != 0) 
                {
                    dp[i][j] = dp[i][j-1] + grid[i][j];
                    continue;
                }
                 if(j == 0 && i != 0)
                 {
                    dp[i][j] = dp[i-1][j] + grid[i][j];
                    continue;
                 }
                dp[i][j] = min(dp[i-1][j] , dp[i][j-1]) + grid[i][j];
            }
        }
        return dp[n-1][m-1];
        
    }
    
 };




```

空间压缩

```cpp

#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    int minPathSum(vector<vector<int>>& grid) {
        return f(grid);
    }

  	//dp[i][j]  从0 ，0 到 i， j 的最短路径

    int dp[2][210];
    
    int f(vector<vector<int>>& grid )
    {
        int n = grid.size();
        int m = grid[0].size();
        //init 
        //滚动数组交替
        int now = 0 , old = 1;
        
        for(int i = 0 ; i < n ; i++)
        {
            swap(now , old);
            for(int j = 0 ; j < m ; j++)
            {
                 if(i == 0 && j == 0)
                 {
                    dp[now][j] = grid[i][j];
                    continue;
                 }
         		if(i == 0 && j != 0) 
                {
                    dp[now][j] = dp[now][j-1] + grid[i][j];
                    continue;
                }
                 if(j == 0 && i != 0)
                 {
                    dp[now][j] = dp[old][j] + grid[i][j];
                    continue;
                 }
                dp[now][j] = min(dp[old][j] , dp[now][j-1]) + grid[i][j];
            }
        }
        return dp[now][m-1];
        
    }
    
 };
```

