># 最低票价
>
>## 题目描述
>
>暑假到了，初一的同学们提前了一年时间制定好了旅行计划。
>
>在接下来的一年时间里，他们要出游的日子是一个$days$的序列。
>
>每一个数都是一个从 $1$到 $365$的整数。
>
>他们打算乘车出游。
>
>车票有**三种不同的售卖方法**：
>
>- 一张为期**1天**的通行证价格为$costs[0]$元；
>
>- 一张为期**7天**的通行证价格为$costs[1]$元；
>
>- 一张为期**30天**的通行证价格为$costs[2]$元。
>
>通行证允许为期天数内无限制的旅行。
>
>比如，如在第二天得到一张**为期七天**的通行证，那就可以连着旅行七天：第二天、第三天、第四天、第五天、第六天、第七天和第八天。
>
>请求出想要完成在给定的计划序列 $days$中给出的每一天的旅行所需要的最低费用。
>
>## 输入格式
>
>第一行包含一个整数 $n$，表示 $days$数组的长度。
>
>第二行包含 $n$个整数，表示 $days[i]$。
>
>第三行包含 $3$个整数，表示 $costs[i]$。
>
>## 输出格式
>
>一个整数，表示旅行所需要的最低消费。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>6
>1 4 6 7 8 20
>2 7 15
>```
>
>### 样例输出 #1
>
>```
>11
>```
>
>## 提示
>
>$1≤n≤365$,
>
>$1≤days[i]≤365$,
>
>$days$按顺序严格递增，
>
>$1≤costs[i]≤1000。$
>
>



1.暴力递归 + 记忆化搜索

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N= 370;
int n;
int days[N];
int costs[4];
/**
	定义dfs递归函数：dfs(i) : 从下标i开始到最后的最低票价
	递推关系: dfs(i) = dfs(i + 1) + costs;
**/

int mem[N];//记忆数组
int dfs(int i) 
{
    if(mem[i]) return mem[i];
    if(i > n)
    {
        mem[i] = 0;
        return 0;
    }
    int ans = INT_MAX;
    for(int j = 1; j <= 3 ; j++)
    {
     	int k = i;
        int plus = 0;
        if(j == 1) plus = 1;
        if(j == 2) plus = 7;
        if(j == 3) plus = 30;
        while(days[i] + plus > days[k] && k <= n)
        {
            k ++;
        }
        ans = min(ans , costs[j] + dfs(k));
    }
    mem [i] = ans;
    return ans;
}

int main()
{	
    cin >> n;
    for(int i = 1; i <= n; i++) cin >> days[i];
    for(int i = 1; i <= 3 ; i++) cin >> costs[i];
    
    cout << dfs(1);
 
    return 0;
}


```



记忆化搜索改递推

```cpp
#include <bits/stdc++.h>

const int N = 370;
using namespace std;
//依赖关系dp[i] 依赖于 dp[i + 1] 
int days[N] ,costs[4];
int n;
int dp[N];
void solve()
{
    for(int i = n; i >= 1 ; i-- )
    {
        int ans = INT_MAX;
        for(int j = 1; j < 3 ; k ++)
        {
         	int k = i;
         	int plus = 0;
         	if(j == 1) plus = 1;
         	if(j == 2) plus = 7;
         	if(j == 3) plus = 30;
         	while(days[i] + plus > days[k] && k <= n)
         	{
         	    k ++;
         	}
         	ans = min(ans , costs[j] + dp[k];
        }
    }
    
}
    

int main()
{
	cin >> n;
    for(int i = 1; i <= n; i++) cin >> days[i];
    for(int i = 1; i <= 3 ; i++) cin >> costs[i];
    solve();
    
    return 0;
}


```
