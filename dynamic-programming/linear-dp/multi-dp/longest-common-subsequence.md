1.递归+记忆化搜搜

```cpp
#include <bits/stdc++.h>

using namespace std;
class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {
        return dfs(text1 , text2 , text1.size() , text2.size());
    }   
    int mem[1010][1010];
    int dfs(string s1 , string s2 , int len1 , int len2)
    {
        if(mem[len1][len2]) return mem[len1][len2];
        if(len1 == 0 || len2 == 0)
        {
            mem[len1][len2] = 0;
            return 0;
        }
        int ans;
        if(s1[len1 - 1] == s2[len2 -1])
        {
            ans = dfs(s1 , s2 , len1-1 , len2 -1) + 1;
        }else
        {
            ans =max(dfs(s1 , s2 , len1 - 1, len2 ) , dfs(s1 , s2 , len1, len2-1 )); 
        }
        mem[len1][len2] = ans;
        return ans;
    }

    
};

```

递推

```cpp
    #include <bits/stdc++.h>

    using namespace std;
    class Solution {
    public:
        int longestCommonSubsequence(string text1, string text2) {
            return f(text1 , text2);
        }   
        int mem[1010][1010];
        int dfs(string s1 , string s2 , int len1 , int len2)
        {
            if(mem[len1][len2]) return mem[len1][len2];
            if(len1 == 0 || len2 == 0)
            {
                mem[len1][len2] = 0;
                return 0;
            }
            int ans;
            if(s1[len1 - 1] == s2[len2 -1])
            {
                ans = dfs(s1 , s2 , len1-1 , len2 -1) + 1;
            }else
            {
                ans =max(dfs(s1 , s2 , len1 - 1, len2 ) , dfs(s1 , s2 , len1, len2-1 )); 
            }
            mem[len1][len2] = ans;
            return ans;
        }

        int dp[1010][1010];
        int f(string s1 , string s2)
        {
            dp[0][0] = dp[0][1] = dp[1][0] = 0;
            for(int i = 1 ; i <= s1.size() ; i++)
            {
                for(int j = 1 ; j <= s2.size() ; j++)
                {
                    if(s1[i-1] == s2[j-1]) dp[i][j] = dp[i-1][j-1] + 1;
                    else
                    {
                        dp[i][j] = max(dp[i-1][j] , dp[i][j-1]);
                    } 
                }
            }
            return dp[s1.size()][s2.size()];
        }
        
    };

```

3.滚动数组优化

```cpp
    #include <bits/stdc++.h>

    using namespace std;
    class Solution {
    public:
        int longestCommonSubsequence(string text1, string text2) {
            return f(text1 , text2);
        }   

        int dp[2][1010];
        int f(string s1 , string s2)
        {
            int now = 0 , old = 1;
            dp[0][0] = dp[0][1] = dp[1][0] = 0;
            for(int i = 1 ; i <= s1.size() ; i++)
            {
                swap(now , old);
                for(int j = 1 ; j <= s2.size() ; j++)
                {
                    if(s1[i-1] == s2[j-1]) dp[now][j] = dp[old][j-1] + 1;
                    else
                    {
                        dp[now][j] = max(dp[old][j] , dp[now][j-1]);
                    } 
                }
            }
            return dp[now][s2.size()];
        }        
    };

```

