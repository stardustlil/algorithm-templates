> 输入一个字符串 Str*St**r* ，输出 Str*St**r* 里最长回文子串的长度。
>
> 回文串：指 aba*aba* 、 abba*abba* 、 cccbccc*ccc**b**ccc* 、 aaaa*aaaa* 这种左右对称的字符串。
>
> 串的子串：一个串的子串指此（字符）串中**连续**的一部分字符构成的子（字符）串
> 例如 abc*ab**c* 这个串的子串：空串、 a*a* 、 b*b* 、 c*c* 、 ab*ab* 、 bc*b**c* 、 abc*ab**c*
>
> ### Input
>
> 输入 Str（ Str 的长度 ≤1000≤1000 )
>
> ### Output
>
> 输出最长回文子串的长度 L*L* 。
>
> ### Sample 1
>
> | Inputcopy | Outputcopy |
> | --------- | ---------- |
> | `daabaac` | `5`        |



```cpp

//定义dfs(i , j) 从i, 到j的区间最长回文子序列长度
/*
    (1) s[l] == s[r] return dfs(l + 1 , r - 1) + 2;
    (2) s[l] != s[r] return max(dfs(l + 1 , r) , (dfs(l , r - 1)));
*/

class Solution {
public:
    int longestPalindromeSubseq(string s) {
        return f(s);
    }

    int mem[1010][1010];
    int dfs(string s, int l , int r)
    {
        if(mem[l][r]) return mem[l][r];
        if(l == r) return 1;
        if(l + 1 == r) return s[l] == s[r] ? 2 : 1;
        int ans;
        if(s[l] == s[r]) ans = dfs(s , l + 1, r - 1) + 2;
        else ans = max(dfs(s , l + 1 , r) , dfs(s , l ,  r - 1));
        mem[l][r] = ans;
        return ans;  
    }

    //常规递推
    int dp[1010][1010];

    int f(string s)
    {
        int n = s.size();
    
        for(int i = n-1 ;  i >= 0; i--) 
            for(int j = i ; j < n ; j ++)
            {
                if(i == j) dp[i][j] = 1;
                else if(i + 1== j) dp[i][j] = s[i] == s[j] ? 2 : 1;
                else if(s[i] == s[j]) dp[i][j] = 2 + dp[i + 1][j - 1];
                else dp[i][j] = max(dp[i + 1][j] , dp[i][j - 1]);
            }
        
        return dp[0][n - 1];
    }
    //滚动数组优化
    int f(string s)
    {
        int now = 0 , old = 1;
        int n = s.size();
        for(int i = n-1 ;  i >= 0; i--) 
        {
            swap(now , old);
            for(int j = i ; j < n ; j ++)
            {
                if(i == j) dp[now][j] = 1;
                else if(i + 1== j) dp[now][j] = s[i] == s[j] ? 2 : 1;
                else if(s[i] == s[j]) dp[now][j] = 2 + dp[old][j - 1];
                else dp[now][j] = max(dp[old][j] , dp[now][j - 1]);
            }
        }
        
        return dp[now][n - 1];
    }
};
```



