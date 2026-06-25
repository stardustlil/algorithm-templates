# 编辑距离

## 题目描述

设 $A$ 和 $B$ 是两个字符串。我们要用最少的字符操作次数，将字符串 $A$ 转换为字符串 $B$。这里所说的字符操作共有三种：

1. 删除一个字符；
2. 插入一个字符；
3. 将一个字符改为另一个字符。

$A, B$ 均只包含小写字母。

## 输入格式

第一行为字符串 $A$；第二行为字符串 $B$；字符串 $A, B$ 的长度均小于 $2000$。

## 输出格式

只有一个正整数，为最少字符操作次数。

## 样例 #1

### 样例输入 #1

```
sfdqxbw
gfdgw
```

### 样例输出 #1

```
4
```

## 提示

对于 $100 \%$ 的数据，$1 \le |A|, |B| \le 2000$。



## 解法一 (DFS + 记忆化搜索)

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2010;

int mem[N][N];

char s1[N] , s2[N];

int dfs(int len1, int len2)
{
 	if(mem[len1][len2] != -1) return mem[len1][len2];   
    int temp;
    if(len1 == 0)
    {
        temp = len1;
        mem[len1][len2] = temp;
        return temp;
    }
    if(len2 == 0)
    {
        temp = len2;
        mem[len1][len2] = temp;
    	return temp;
    }
    if(s1[len1] == s2[len2])
    {
        temp = dfs(len1-1,len2-1);
    }else 
    {
        int t = (dfs(len1- 1, len2) < dfs(len1, len2-1)?dfs(len1-1,len2):dfs(len1,len2-1));
        temp = min(t , dfs(len1 -1, len2 - 1)) + 1;
    }
    mem[len1][len2] = temp;
    return temp;
}

int main()
{
    cin >> s1+1  >> s2+1;
    memset(mem, -1, sizeof(mem));
    cout << dfs(strlen(s1+1) , strlen(s2+1));
    return 0;
}


```



## 解法二 DP数组优化

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 2010;

int dp[N][N];
char s1[N] , s2[N];


int main()
{
    cin >> s1+1  >> s2+1;
    memset(dp,0,sizeof(dp));
    //init
    for(int i = 0; i <= strlen(s1+1); i++) dp[i][0] = i;
    for(int j = 0; j <= strlen(s2+1); j++) dp[0][j] = j;
    
    for(int i = 1; i <= strlen(s1+1) ; i++)
    {
        for(int j = 1; j <= strlen(s2+1); j++)
        {
            if(s1[i] == s2[j])
            {
                dp[i][j] = dp[i-1][j-1];
            }else 
            {
                int t = (dp[i-1][j] < dp[i][j-1])?dp[i-1][j] : dp[i][j-1];
                dp[i][j] = min(dp[i-1][j-1] , t) + 1;
            }
        }
    }

    cout << dp[strlen(s1+1)][strlen(s2+1)];

    return 0;
}


```

