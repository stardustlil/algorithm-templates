# 1.疯狂的采药

## 题目描述

>## 题目背景
>
>此题为纪念 LiYuxiang 而生。
>
>## 题目描述
>
>LiYuxiang 是个天资聪颖的孩子，他的梦想是成为世界上最伟大的医师。为此，他想拜附近最有威望的医师为师。医师为了判断他的资质，给他出了一个难题。医师把他带到一个到处都是草药的山洞里对他说：“孩子，这个山洞里有一些不同种类的草药，采每一种都需要一些时间，每一种也有它自身的价值。我会给你一段时间，在这段时间里，你可以采到一些草药。如果你是一个聪明的孩子，你应该可以让采到的草药的总价值最大。”
>
>如果你是 LiYuxiang，你能完成这个任务吗？
>
>此题和原题的不同点：
>
>$1$. 每种草药可以无限制地疯狂采摘。
>
>$2$. 药的种类眼花缭乱，采药时间好长好长啊！师傅等得菊花都谢了！
>
>## 输入格式
>
>输入第一行有两个整数，分别代表总共能够用来采药的时间 $t$ 和代表山洞里的草药的数目 $m$。
>
>第 $2$ 到第 $(m + 1)$ 行，每行两个整数，第 $(i + 1)$ 行的整数 $a_i, b_i$ 分别表示采摘第 $i$ 种草药的时间和该草药的价值。
>
>## 输出格式
>
>输出一行，这一行只包含一个整数，表示在规定的时间内，可以采到的草药的最大总价值。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>70 3
>71 100
>69 1
>1 2
>```
>
>### 样例输出 #1
>
>```
>140
>```
>
>## 提示
>
>#### 数据规模与约定
>
>- 对于 $30\%$ 的数据，保证 $m \le 10^3$ 。
>- 对于 $100\%$ 的数据，保证 $1 \leq m \le 10^4$，$1 \leq t \leq 10^7$，且 $1 \leq m \times t \leq 10^7$，$1 \leq a_i, b_i \leq 10^4$。
>
>

## 状态分析

>* 状态定义：$f(i , j) 考虑前i个草药， 剩余j时间内能够采摘的最大价值$
>* 状态转移：$f(i , j) = \max(f(i - 1 , j),(\sum_1^kf(i - 1 , j - {k * v[i]}) + k * w[i])$
>
>* 状态优化：$f(i , j) = max(f(i - 1 , j) , f(i , j - w[i]) + v[i]) $

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int N = 1e4+10 , M = 1e7+10;

int w[N] , v[N];

long long dp[M];
int n , m;
void solve()
{
    cin >> m >> n;
    for(int i = 1 ; i <= n ; i ++) cin >> v[i] >> w[i];
    
    for(int i = 1 ; i <= n ; i ++)
    {
        for(int j = v[i] ; j <= m ; j ++)
        {
            dp[j] = max(dp[j] , dp[j - v[i]] + w[i]);
        }
    }
    cout << dp[m];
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

# 2.整数划分

## 题目描述

>### 问题描述
>
>给定一个正整数 `n`，要求求出 `n` 共有多少种不同的划分方法。划分方式的定义如下：
>
>- 将 `n` 表示为若干个正整数之和，形如：
>  n=n1+n2+⋯+nkn = n_1 + n_2 + \dots + n_kn=n1+n2+⋯+nk
>- 其中 `n_1 ≥ n_2 ≥ ... ≥ n_k` 且 `k ≥ 1`，即每个划分中的数是递减的，且至少包含一个数。
>
>### 输入格式
>
>- 输入一个整数 `n`（1 ≤ n ≤ 1000）。
>
>### 输出格式
>
>- 输出一个整数，表示 `n` 的划分数目。由于结果可能很大，请对 109+710^9 + 7109+7 取模。
>
>### 样例输入
>
>```
>5
>```
>
>### 样例输出
>
>```
>7
>```
>
>### 解析
>
>要求的是正整数 `n` 的**划分数目**。划分数目是指将 `n` 表示为多个正整数之和的方式数，并且这些数是递减排列的。
>
>例如，对于 `n = 5`，可以有以下 7 种划分方式：
>
>```
>5 = 5
>5 = 4 + 1
>5 = 3 + 2
>5 = 3 + 1 + 1
>5 = 2 + 2 + 1
>5 = 2 + 1 + 1 + 1
>5 = 1 + 1 + 1 + 1 + 1
>```
>
>所以，`n = 5` 的划分数是 `7`。

## 法1：完全背包

>* 状态定义：$f(i , j) 考虑前i个数，选任意个数，累加和为j的方案数$
>* 状态转移:  $f(i , j) = f(i - 1 , j) + \sum_1 ^k f(i - 1, j - k*i)$

### 状态优化思路

由状态转移公式可知：
$$
f(i , j) = f(i - 1, j) + \sum_1^kf(i - 1 , j - k * i)
$$

$$
f(i , j - i) = f(i - 1 , j - i) + \sum_1 ^ k f(i - 1 , j - (k + 1) *i)
$$
经合并：

$$
f(i , j) = f(i - 1 , j) + f(i , j - i)
$$


### 代码1：未空间优化

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int N = 1010 , MOD = 1e9+7;

int f[N][N];
int n;

//完全背包
//f[i][j]：考虑前i个数，每个数选或不选，和恰好为j的方法数量。
//f[i][j] = f[i - 1][j] + f[i - 1][j - i] + f[i - 1][j - 2 * i] + f[i -  1][j - 3 * i] + ....;
//优化后 f[i][j] = f[i - 1][j] + f[i][j - i];

void solve()
{
    cin >> n;
    //init
    //累加和为0的方案只有1
    f[0][0] = 1;
    for(int i = 0 ; i <= n ; i++) f[i][0] = 1; 
    
    for(int i = 1 ; i <= n ; i ++)
    {
        for(int j = 1; j <= n ; j ++)
        {
            f[i][j] = f[i - 1][j];
            if(j >= i) f[i][j] = (f[i][j] + f[i][j - i])%MOD;
        }
    }
    cout << f[n][n] << endl;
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

### 代码2：空间优化版本

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int N = 1010 , MOD = 1e9+7;

int f[N];
int n;

//完全背包
//f[i][j]：考虑前i个数，每个数选或不选，和恰好为j的方法数量。
//f[i][j] = f[i - 1][j] + f[i - 1][j - i] + f[i - 1][j - 2 * i] + f[i -  1][j - 3 * i] + ....;
//优化后 f[i][j] = f[i - 1][j] + f[i][j - i];

void solve()
{
    cin >> n;
    //init
    //累加和为0的方案只有1
    f[0] = 1; 
    for(int i = 1 ; i <= n ; i ++)
    {
        //从j >= i 开始枚举
        for(int j = i ; j <= n; j ++)
        {
            f[j] = (f[j] + f[j - i])%MOD;
        }
    }
    cout << f[n] << endl;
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
