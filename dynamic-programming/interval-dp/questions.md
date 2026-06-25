## 1.预测赢家

>
>
>给你一个整数数组 `nums` 。玩家 1 和玩家 2 基于这个数组设计了一个游戏。
>
>玩家 1 和玩家 2 轮流进行自己的回合，玩家 1 先手。开始时，两个玩家的初始分值都是 `0` 。每一回合，玩家从数组的任意一端取一个数字（即，`nums[0]` 或 `nums[nums.length - 1]`），取到的数字将会从数组中移除（数组长度减 `1` ）。玩家选中的数字将会加到他的得分上。当数组中没有剩余数字可取时，游戏结束。
>
>如果玩家 1 能成为赢家，返回 `true` 。如果两个玩家得分相等，同样认为玩家 1 是游戏的赢家，也返回 `true` 。你可以假设每个玩家的玩法都会使他的分数最大化。
>
> 
>
>**示例 1：**
>
>```
>输入：nums = [1,5,2]
>输出：false
>解释：一开始，玩家 1 可以从 1 和 2 中进行选择。
>如果他选择 2（或者 1 ），那么玩家 2 可以从 1（或者 2 ）和 5 中进行选择。如果玩家 2 选择了 5 ，那么玩家 1 则只剩下 1（或者 2 ）可选。 
>所以，玩家 1 的最终分数为 1 + 2 = 3，而玩家 2 为 5 。
>因此，玩家 1 永远不会成为赢家，返回 false 。
>```
>
>**示例 2：**
>
>```
>输入：nums = [1,5,233,7]
>输出：true
>解释：玩家 1 一开始选择 1 。然后玩家 2 必须从 5 和 7 中进行选择。无论玩家 2 选择了哪个，玩家 1 都可以选择 233 。
>最终，玩家 1（234 分）比玩家 2（12 分）获得更多的分数，所以返回 true，表示玩家 1 可以成为赢家。
>```
>
> 
>
>**提示：**
>
>- `1 <= nums.length <= 20`
>- `0 <= nums[i] <= 107`

```cpp
#include <bits/stdc++.h>

using namespace std;

typedef pair<int ,int >pii;

const int N = 30;

class Solution {
public:
    bool predictTheWinner(vector<int>& nums) {
        return solve(nums);
    }
    
    //暴力递归
    int f1(vector<int>& nums , int l , int r)
    {
        if(l == r) return nums[l];
        if(l + 1 == r)
        {
            return max(nums[l] , nums[r]);
        }
        //不止两个数
        int cas1 = nums[l] + min(f1(nums ,l + 2 , r) , f1(nums,l + 1 , r -1));
        int cas2 = nums[r] + min(f1(nums , l , r - 2) , f1(nums , l + 1 , r - 1));
        return max(cas1 , cas2);
    }
    
    
    int dp[N][N];
    //动态规划
    int f2(vector<int>& nums)
    {
        int n = nums.size();
        //init
        for(int i = 0 ; i < n ; i++)
        {
            dp[i][i] = nums[i];
            dp[i][i + 1] = max(nums[i] , nums[i + 1]);
        }
        for(int l = n - 3 ; l >= 0 ; l --)
        {
            for(int r = l + 2 ; r < n ; r ++)
            {
                int c1 = nums[l] + min(dp[l+2][r] , dp[l + 1][r - 1]);
                int c2 = nums[r] + min(dp[l][r - 2] , dp[l + 1][r - 1]);
                dp[l][r] = min(c1 , c2);
            }
        }
        return dp[0][n - 1];
    }

    bool solve(vector<int>& nums)
    {
        int sum = 0;
        for(auto i : nums)
        {
            sum += i;
        }
        
        int s1 = f2(nums);
        int s2 = sum - s1;
        return s1 >= s2;
    }
};
```

## 2.多边形三角剖分的最低得分

你有一个凸的 `n` 边形，其每个顶点都有一个整数值。给定一个整数数组 `values` ，其中 `values[i]` 是第 `i` 个顶点的值（即 **顺时针顺序** ）。

假设将多边形 **剖分** 为 `n - 2` 个三角形。对于每个三角形，该三角形的值是顶点标记的**乘积**，三角剖分的分数是进行三角剖分后所有 `n - 2` 个三角形的值之和。

返回 *多边形进行三角剖分后可以得到的最低分* 。




**示例 1：**

![img](https://assets.leetcode.com/uploads/2021/02/25/shape1.jpg)

```
输入：values = [1,2,3]
输出：6
解释：多边形已经三角化，唯一三角形的分数为 6。
```

**示例 2：**

![img](https://assets.leetcode.com/uploads/2021/02/25/shape2.jpg)

```
输入：values = [3,7,4,5]
输出：144
解释：有两种三角剖分，可能得分分别为：3*7*5 + 4*5*7 = 245，或 3*4*5 + 3*4*7 = 144。最低分数为 144。
```

**示例 3：**

![img](https://assets.leetcode.com/uploads/2021/02/25/shape3.jpg)

```
输入：values = [1,3,1,4,1,5]
输出：13
解释：最低分数三角剖分的得分情况为 1*1*3 + 1*1*4 + 1*1*5 + 1*1*1 = 13。
```

 

**提示：**

- `n == values.length`
- `3 <= n <= 50`
- `1 <= values[i] <= 100`

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 110 , INF = 0x3f3f3f3f; 



class Solution {
public:
    int minScoreTriangulation(vector<int>& values) {
        return f(values);
    }
    
    //暴力递归
    int dfs(vector<int> & a , int l , int r)
    {
        if(l == r || l + 1== r) return 0;
        int ans = INT_MAX;
        for(int i = l + 1 ; i < r ; i++)
        {
            //枚举面积
            int s = a[l] * a[r] * a[i] + dfs(a , l , i) + dfs(a , i , r);
            ans = min(ans , s);
        }
        return ans;
    }

    int dp[N][N];

    int f(vector<int> a)
    {
        int n = a.size();
        //init
        for(int i = 0 ; i < n - 1 ; i++)
        {
            dp[i][i] = 0;
            dp[i][i+1] = 0;
        }
        for(int l = n - 3 ; l >= 0 ; l --)
        {
            for(int r = l + 2 ; r < n ; r ++)
            {
                int ans = INT_MAX;
                for(int i = l + 1 ; i < r ; i++)
                {
                    int s = a[l] * a[r] * a[i] + dp[l][i] + dp[i][r];
                    ans = min(ans , s);
                }
                dp[l][r] = ans;
            }
        }
        return dp[0][n-1];
    }

    int solve(vector<int> &a)
    {
        int n = a.size();
        return dfs(a , 0 , n - 1);
    }

};

```

## 3.切棍子的最小成本

>有一根长度为 `n` 个单位的木棍，棍上从 `0` 到 `n` 标记了若干位置。例如，长度为 **6** 的棍子可以标记如下：
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/08/09/statement.jpg)
>
>给你一个整数数组 `cuts` ，其中 `cuts[i]` 表示你需要将棍子切开的位置。
>
>你可以按顺序完成切割，也可以根据需要更改切割的顺序。
>
>每次切割的成本都是当前要切割的棍子的长度，切棍子的总成本是历次切割成本的总和。对棍子进行切割将会把一根木棍分成两根较小的木棍（这两根木棍的长度和就是切割前木棍的长度）。请参阅第一个示例以获得更直观的解释。
>
>返回切棍子的 **最小总成本** 。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/08/09/e1.jpg)
>
>```
>输入：n = 7, cuts = [1,3,4,5]
>输出：16
>解释：按 [1, 3, 4, 5] 的顺序切割的情况如下所示：
>
>第一次切割长度为 7 的棍子，成本为 7 。第二次切割长度为 6 的棍子（即第一次切割得到的第二根棍子），第三次切割为长度 4 的棍子，最后切割长度为 3 的棍子。总成本为 7 + 6 + 4 + 3 = 20 。
>而将切割顺序重新排列为 [3, 5, 1, 4] 后，总成本 = 16（如示例图中 7 + 4 + 3 + 2 = 16）。
>```
>
>**示例 2：**
>
>```
>输入：n = 9, cuts = [5,6,1,4,2]
>输出：22
>解释：如果按给定的顺序切割，则总成本为 25 。总成本 <= 25 的切割顺序很多，例如，[4, 6, 5, 2, 1] 的总成本 = 22，是所有可能方案中成本最小的。
>```
>
> 
>
>**提示：**
>
>- `2 <= n <= 10^6`
>- `1 <= cuts.length <= min(n - 1, 100)`
>- `1 <= cuts[i] <= n - 1`
>- `cuts` 数组中的所有整数都 **互不相同**
>
>



```cpp
#include <bits/stdc++.h>

using namespace std;
const int N = 110;


class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        return f(n , cuts);
    }

    int dfs(vector<int>&arr , int l , int r)
    {
        if(l > r) return 0;
        if(l == r) return arr[r + 1] - arr[l - 1];
        
        int ans = INT_MAX;
        //枚举切点
        for(int k = l ; k <= r ; k++)
        {
            ans = min(ans , dfs(arr , l , k - 1) + dfs(arr , k + 1 , r));
        }
        ans += arr[r + 1] - arr[l - 1];
        return ans;
    }

    int dp[N][N];
    int f(int n , vector<int> &cuts)
    {
        //预处理结构
        int m = cuts.size();
        sort(cuts.begin(), cuts.end());
        vector<int>arr (m + 2);
        arr[0] = 0;
        for(int i = 1 ; i <= m ; i++) arr[i] = cuts[i - 1];
        arr[m + 1] = n;

        //init
        for(int i = 1 ; i <= m ; i++) dp[i][i] = arr[i+ 1] - arr[i-1];
        for(int l = m - 1 ; l >= 1 ; l--)
        {
            for(int r = l + 1; r <= m ; r ++)
            {
                int ans = INT_MAX;
                for(int k = l ; k <= r ; k++)
                {
                    ans = min(ans , dp[l][k - 1] + dp[k + 1][r]);
                }
                ans += arr[r + 1]- arr[l - 1];
                dp[l][r] = ans;
            }
        }

        return dp[1][m];
    }

    int solve(int n , vector<int> cuts)
    {
        int m = cuts.size();
        sort(cuts.begin() , cuts.end());
        //预处理结构
        vector<int> arr(m + 2);
        arr[0] = 0;
        for(int i = 1 ; i <= m ; i++)
        {
            arr[i] = cuts[i - 1];
        }
        arr[m + 1] = n;
        return dfs(arr , 1 , m);
    }
};
```

## 4.戳气球

>有 `n` 个气球，编号为`0` 到 `n - 1`，每个气球上都标有一个数字，这些数字存在数组 `nums` 中。
>
>现在要求你戳破所有的气球。戳破第 `i` 个气球，你可以获得 `nums[i - 1] * nums[i] * nums[i + 1]` 枚硬币。 这里的 `i - 1` 和 `i + 1` 代表和 `i` 相邻的两个气球的序号。如果 `i - 1`或 `i + 1` 超出了数组的边界，那么就当它是一个数字为 `1` 的气球。
>
>求所能获得硬币的最大数量。
>
> 
>
>**示例 1：**
>
>```
>输入：nums = [3,1,5,8]
>输出：167
>解释：
>nums = [3,1,5,8] --> [3,5,8] --> [3,8] --> [8] --> []
>coins =  3*1*5    +   3*5*8   +  1*3*8  + 1*8*1 = 167
>```
>
>**示例 2：**
>
>```
>输入：nums = [1,5]
>输出：10
>```
>
> 
>
>**提示：**
>
>- `n == nums.length`
>- `1 <= n <= 300`
>- `0 <= nums[i] <= 100`

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 310;

int a[N];
int dp[N][N];
class Solution {
public:
    int maxCoins(vector<int>& nums) {
        return solve(nums);    
    }

    int dfs(int a[], int l , int r)
    {
        if(l > r) return 0;
        if(l == r) return a[l - 1] * a[l] * a[l + 1];
        //枚举最后打爆的气球
        int ans = max(a[l] * a[l - 1] * a[r + 1] + dfs(a,l + 1 , r) , dfs(a , l , r - 1) + a[r] * a[r + 1] * a[l -1]);
        for(int k = l + 1 ; k < r ; k ++)
        {
            ans = max(ans , a[l - 1] * a[k] * a[r + 1] + dfs(a , l , k - 1) + dfs(a , k + 1 , r));
        } 
        return ans;
    }

    


    int solve(vector<int> &nums)
    {
        int n = nums.size();
        a[0] = 1;
        a[n+1] = 1;
        for(int i = 1 ; i <= n ; i++) a[i] = nums[i-1]; 
        //dp
        for(int i = 1 ; i <= n ; i++) dp[i][i] =  a[i - 1] * a[i] * a[i + 1];
        for(int l = n - 1; l >= 1 ; l --)
        {
            for(int r = l + 1; r <= n ; r ++)
            {
                int ans = max(a[l] * a[l - 1] * a[r + 1] + dp[l + 1][r] ,dp[l][r - 1] + a[r] * a[r + 1] * a[l -1]);
                for(int k = l + 1 ; k < r ; k ++)
                {
                    ans = max(ans , a[l - 1] * a[k] * a[r + 1] + dp[l][k - 1] +dp[k + 1][r]);
                } 
                dp[l][r] = ans;
            }
        }
        return dp[1][n];
    }
};
```

## 5.布尔运算

>
>
>给定一个布尔表达式和一个期望的布尔结果 result，布尔表达式由 `0` (false)、`1` (true)、`&` (AND)、 `|` (OR) 和 `^` (XOR) 符号组成。实现一个函数，算出有几种可使该表达式得出 result 值的括号方法。
>
>**示例 1:**
>
>```
>输入: s = "1^0|0|1", result = 0
>
>输出: 2
>解释: 两种可能的括号方法是
>1^(0|(0|1))
>1^((0|0)|1)
>```
>
>**示例 2:**
>
>```
>输入: s = "0&0&0&1^1|0", result = 1
>
>输出: 10
>```
>
>**提示：**
>
>- 运算符的数量不超过 19 个

```cpp
//记忆化搜索
#include <bits/stdc++.h>

using namespace std;

const int N = 50;

int mem[N][N][2];
int dfs(string s,int l , int r , int res)
{
    if(mem[l][r][res] != -1) return mem[l][r][res];
    if(l == r) return s[l]-'0' == res ? 1 : 0;
    int ans = 0;
    if(res == 0)
    {
        for(int k = l + 1; k <= r - 1; k +=2 )
        {
            if(s[k] == '&')   
            {
                ans += dfs(s , l , k - 1 , 0) * dfs(s , k + 1 , r , 1);
                ans += dfs(s , l , k - 1, 1) * dfs(s , k + 1 , r , 0);
                ans += dfs(s , l , k - 1 , 0) * dfs(s , k + 1 , r , 0); 
            }
            if(s[k] == '|')
            {
                ans += dfs(s , l , k - 1, 0) * dfs(s , k + 1 , r , 0);
            }
            if(s[k] == '^')
            {
                ans += dfs(s , l , k - 1, 0) * dfs(s, k + 1 , r , 0);
                ans += dfs(s , l , k - 1 ,1) * dfs(s , k + 1, r , 1);
            }
        }
    }else
    {
        for(int k = l + 1; k <= r - 1; k +=2 )
        {
            if(s[k] == '&')   
            {
                ans += dfs(s , l , k - 1 , 1) * dfs(s , k + 1 , r , 1);
            }
            if(s[k] == '|')
            {
                ans += dfs(s , l , k - 1, 1) * dfs(s , k + 1 , r , 0);
                ans += dfs(s , l , k - 1, 0) * dfs(s , k + 1 , r , 1);
                ans += dfs(s , l , k - 1, 1) * dfs(s , k + 1 , r , 1);
            }
            if(s[k] == '^')
            {
                ans += dfs(s , l , k - 1, 0) * dfs(s, k + 1 , r , 1);
                ans += dfs(s , l , k - 1 ,1) * dfs(s , k + 1, r , 0);
            }
        }
    } 
    mem[l][r][res] = ans;
    return ans;
}

int solve(string s , int result)
{
    memset(mem, -1 , sizeof(mem));
    int n = s.length();
    return dfs(s , 0 , n - 1 , result);
}


class Solution {
public:
    int countEval(string s, int result) {
        return solve(s , result);
    }
};
```

## 6.奇怪的打印机

>有台奇怪的打印机有以下两个特殊要求：
>
>- 打印机每次只能打印由 **同一个字符** 组成的序列。
>- 每次可以在从起始到结束的任意位置打印新字符，并且会覆盖掉原来已有的字符。
>
>给你一个字符串 `s` ，你的任务是计算这个打印机打印它需要的最少打印次数。
>
> 
>
>**示例 1：**
>
>```
>输入：s = "aaabbb"
>输出：2
>解释：首先打印 "aaa" 然后打印 "bbb"。
>```
>
>**示例 2：**
>
>```
>输入：s = "aba"
>输出：2
>解释：首先打印 "aaa" 然后在第二个位置打印 "b" 覆盖掉原来的字符 'a'。
>```

```cpp
#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f;
int mem[110][110];
int dfs(string s,int l , int r)
{
    if(mem[l][r] != -1) return mem[l][r];
    if(l == r) return 1;
    int ans = INT_MAX;
    if(s[l] == s[r]) ans = dfs(s , l , r-1);
    else
    {
        for(int k = l ; k < r ; k++)
        {
            ans = min(ans , dfs(s , l , k) + dfs(s , k + 1 ,r));
        }
    } 
    mem[l][r] = ans;
    return ans;
}

int solve(string s)
{
   memset(mem , -1 , sizeof(mem));
   return dfs(s , 0 , s.length() - 1);
}

int dp[110][110];
int f(string s)
{
    int n = s.length();
    //init
    for(int i = 0 ; i< n ; i++)dp[i][i] = 1;
    for(int l = n - 2; l >= 0 ; l --)
    {
        for(int r = l + 1; r < n ; r ++)
        {
            int ans = INT_MAX;
            if(s[l] == s[r]) ans = dp[l][r - 1];
            else
            {
                for(int k = l ; k < r ; k++)
                {
                    ans = min(ans , dp[l][k] + dp[k + 1][r]);
                }
            }
            dp[l][r] = ans;
        }
    }
    return dp[0][n - 1];
}

class Solution {
public:
    int strangePrinter(string s) {
        return f(s);
    }
};

```

## 7.合唱队形

># [HNOI2010] 合唱队
>
>## 题目描述
>
>为了在即将到来的晚会上有更好的演出效果，作为 AAA 合唱队负责人的小 A 需要将合唱队的人根据他们的身高排出一个队形。假定合唱队一共 $n$ 个人，第 $i$ 个人的身高为 $h_i$ 米（$1000 \le h_i \le 2000$），并已知任何两个人的身高都不同。假定最终排出的队形是 $A$ 个人站成一排，为了简化问题，小 A 想出了如下排队的方式：他让所有的人先按任意顺序站成一个初始队形，然后从左到右按以下原则依次将每个人插入最终棑排出的队形中：
>
>- 第一个人直接插入空的当前队形中。
>
>- 对从第二个人开始的每个人，如果他比前面那个人高（$h$ 较大），那么将他插入当前队形的最右边。如果他比前面那个人矮（$h$ 较小），那么将他插入当前队形的最左边。
>
>当 $n$ 个人全部插入当前队形后便获得最终排出的队形。
>
>例如，有 $6$ 个人站成一个初始队形，身高依次为 $1850, 1900, 1700, 1650, 1800, 1750$，  
>那么小 A 会按以下步骤获得最终排出的队形：
>
>- $1850$。
>
>- $1850, 1900$，因为 $1900 > 1850$。
>
>- $1700, 1850, 1900$，因为 $1700 < 1900$。
>
>- $1650, 1700, 1850, 1900$，因为 $1650 < 1700$。
>
>- $1650, 1700, 1850, 1900, 1800$，因为 $1800 > 1650$。
>
>- $1750, 1650, 1700, 1850, 1900, 1800$，因为 $1750 < 1800$。
>
>因此，最终排出的队形是 $1750, 1650, 1700, 1850, 1900, 1800$。
>
>小 A 心中有一个理想队形，他想知道多少种初始队形可以获得理想的队形。
>
>请求出答案对 $19650827$ 取模的值。
>
>## 输入格式
>
>第一行一个整数 $n$。  
>第二行 $n$ 个整数，表示小 A 心中的理想队形。
>
>## 输出格式
>
>输出一行一个整数，表示答案 $\bmod 19650827$ 的值。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>4
>1701 1702 1703 1704
>```
>
>### 样例输出 #1
>
>```
>8
>```
>
>## 提示
>
>对于 $30\%$ 的数据，$n \le 100$。  
>对于 $100\%$ 的数据，$n \le 1000$，$1000 \le h_i \le 2000$。
>
>

**记忆化搜索**

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 1e3+10 , MOD = 19650827;


int n;
int a[N];

int mem[N][N][2];
int dfs(int l , int r , int t)
{
    if(mem[l][r][t] != -1) return mem[l][r][t];
    if(l == r) return 1;
    if(l + 1 == r)
    {
        return a[l] < a[r] ? 1 : 0;
    }
    int ans = 0;
    if(t == 0) //l最后进来
    {
        if(a[l] < a[l + 1]) ans += dfs(l + 1 , r ,0);
        if(a[l] < a[r]) ans += dfs(l + 1 , r , 1);
    }
    else //r最后进来 
    {
        if(a[r] > a[r - 1]) ans += dfs(l , r - 1 , 1);
        if(a[r] > a[l]) ans += dfs(l , r - 1, 0);
    }
    ans %= MOD;
    mem[l][r][t] = ans;
    return ans;
}
void solve()
{
    cin >> n; 
    for(int i = 0 ; i < n ; i++) cin >> a[i];
    memset(mem, -1 , sizeof(mem));
    cout << (dfs(0 , n - 1 , 0) + dfs(0 , n - 1 , 1))%MOD;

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

