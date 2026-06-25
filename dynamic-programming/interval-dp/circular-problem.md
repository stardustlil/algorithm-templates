## 1.环形石子合并

># [NOI1995] 石子合并
>
>## 题目描述
>
>在一个圆形操场的四周摆放 $N$ 堆石子，现要将石子有次序地合并成一堆，规定每次只能选相邻的 $2$ 堆合并成新的一堆，并将新的一堆的石子数，记为该次合并的得分。
>
>试设计出一个算法,计算出将 $N$ 堆石子合并成 $1$ 堆的最小得分和最大得分。
>
>## 输入格式
>
>数据的第 $1$ 行是正整数 $N$，表示有 $N$ 堆石子。
>
>第 $2$ 行有 $N$ 个整数，第 $i$ 个整数 $a_i$ 表示第 $i$ 堆石子的个数。
>
>## 输出格式
>
>输出共 $2$ 行，第 $1$ 行为最小得分，第 $2$ 行为最大得分。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>4
>4 5 9 4
>```
>
>### 样例输出 #1
>
>```
>43
>54
>```
>
>## 提示
>
>$1\leq N\leq 100$，$0\leq a_i\leq 20$。

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 210 , INF = 0x3f3f3f3f;

int a[N];   //开两倍大小
int s[N];  //前缀和数组

int f[N][N]; //区间l , r上的合并最小值
int g[N][N]; //区间l, r上的合并最大值

int n;

void solve()
{
    //预处理
    memset(f , INF , sizeof(f));    
    memset(g , -INF , sizeof(g));
    cin >> n;
    for(int i = 1 ; i <= n ; i++)
    {
        cin >> a[i];
        a[i + n] = a[i];
    }
    //预处理前缀和
    for(int i = 1 ; i <=2*n ; i++)
    {   
        s[i] = a[i] + s[i- 1];
        g[i][i] = 0 , f[i][i] = 0;
    }
    for(int len = 2 ; len <= n ; len ++)
    {
        for(int l = 1; l + len - 1 <= 2 * n ; l ++)
        {
            int r = l + len - 1;
            //枚举切点
            for(int k = l ; k < r ; k++)
            {
                f[l][r] = min(f[l][r] , f[l][k] + f[k + 1][r] + s[r] - s[l - 1]);
                g[l][r] = max(g[l][r] , g[l][k] + g[k + 1][r] + s[r] - s[l - 1]);
            }
        }
    }
    int maxv = -INF , minv = INF;
    for(int i = 1 ; i <= n ; i++)
    {
        maxv = max(g[i][i + n - 1] , maxv);
        minv = min(f[i][i + n - 1] , minv);
    }
    cout << minv << endl;
    cout << maxv << endl;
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

