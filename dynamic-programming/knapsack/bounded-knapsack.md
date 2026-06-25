# 1.多重背包基于二进制优化

## 二进制拆分

```cpp
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 11010;  //最大物品数量
const int MAXV = 11010;	//最大背包容量

int N ;// 物品数量
int V; //背包容量

int w[MAXN];  //存储每件物品的重量
int c[MAXN]; //存储每件物品的价值
int s[MAXN]; //存储每件物品的数量

int dp[MAXV];  //滚动dp数组

//01背包问题滚动数组求解
void knapsack()
{
    //边界处理
	for(int i = 0; i <= V ; i++) dp[i] = 0;
    for(int i = 1; i <= N ; i ++)
        for(int j = V; j >= w[i] ; j --) dp[j] = max(dp[j] , dp[j - w[i]] + c[i]);
}

int main()
{
    int tempw[MAXN] , tempc[MAXN];  //实际上每个物品的属性, 没有经过行拓展之前的属性
    int k = 0;  //储存展开后的标号
    cin >> N >> V;
    
    for(int i = 1 ; i <= N ; i++)
    {
        cin >> tempw[i] >> tempc[i] >> s[i];
    }
    
    //利用二进制优化拓展行
    for(int i = 1; i <= N; i++)
    {
        for(int j = 1 ; j <=s[i] ; j <<=1)
        {
         	k++;  //新拓展一行
            w[k] = tempw[i]*j;
            c[k] = tempc[i]*j;
            s[i] -= j;
        }
		if(s[i] != 0)
        {
            k++;
            w[k] = tempw[i]*s[i];  //剩余件数
            c[k] = tempc[i]*s[i];
        }
    }
    N = k;  //拓展以后的行数
    knapsack();
    cout << dp[V] << endl;
    return 0;
}
   
```





# 1.宝物筛选

## 题目描述

终于，破解了千年的难题。小 FF 找到了王室的宝物室，里面堆满了无数价值连城的宝物。

这下小 FF 可发财了，嘎嘎。但是这里的宝物实在是太多了，小 FF 的采集车似乎装不下那么多宝物。看来小 FF 只能含泪舍弃其中的一部分宝物了。

小 FF 对洞穴里的宝物进行了整理，他发现每样宝物都有一件或者多件。他粗略估算了下每样宝物的价值，之后开始了宝物筛选工作：小 FF 有一个最大载重为 $W$ 的采集车，洞穴里总共有 $n$ 种宝物，每种宝物的价值为 $v_i$，重量为 $w_i$，每种宝物有 $m_i$ 件。小 FF 希望在采集车不超载的前提下，选择一些宝物装进采集车，使得它们的价值和最大。

## 输入格式

第一行为一个整数 $n$ 和 $W$，分别表示宝物种数和采集车的最大载重。

接下来 $n$ 行每行三个整数 $v_i,w_i,m_i$。

## 输出格式

输出仅一个整数，表示在采集车不超载的情况下收集的宝物的最大价值。

## 样例 #1

### 样例输入 #1

```
4 20
3 9 3
5 9 1
9 4 2
8 1 3
```

### 样例输出 #1

```
47
```

## 提示

对于 $30\%$ 的数据，$n\leq \sum m_i\leq 10^4$，$0\le W\leq 10^3$。

对于 $100\%$ 的数据，$n\leq \sum m_i \leq 10^5$，$0\le W\leq 4\times 10^4$，$1\leq n\le 100$。

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1e5+10;

int v[N] , w[N] , m[N];

int new_v[N] , new_w[N];
long long dp[N];
int main()
{
    //二进制拆分
    int n ,W; cin >> n >> W;
    for(int i = 1; i <= n; i++)
    {
        cin >> v[i] >> w[i] >> m[i];
    }

    //二进制拆分
    int k = 0;
    for(int i =1 ; i <= n; i++)
    {
        for(int j = 1; j <= m[i] ; j <<= 1)
        {
            m[i] -= j;
            new_v[++k] = j * v[i];
            new_w[k] = j* w[i];
        }
        if(m[i])
        {
            new_v[++k] = m[i] * v[i];
            new_w[k] = m[i] * w[i];
        }
    }

    //01背包解决
    for(int i = 1; i <= k; i++)   //遍历扩展后的数量
    {
        for(int j = W; j >= new_w[i] ; j--)  //二层循环倒叙遍历
        {
            dp[j] = max(dp[j] , new_v[i] + dp[j - new_w[i]]);
        }
    }

    cout << dp[W] << endl;

}

```

