## 1.动态规划做法 复杂度O（n^2）

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1000;

int a[N];
int dp[N];

/**
 *      dp[i]表示以下标i结尾的数的最长递增子序列
 *      (1)
 *          a[i] > a[j] :dp[i] = max( dp[j] ) + 1;
 *      (2)
 *          a[i] <a[j] :dp[i] = 1;
 *
 * **/

int main()
{
    int n;  cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];

    int ans = 0;

    for(int i = 1; i <= n; i++)
    {
        dp[i] = 1;  //即使左边没有任何数比i小，自己也能形成一个长度1的序列。
        for(int j = 1; j <= i; j ++)   //
        {
            if(a[j] < a[i])   //从左边比a[i] 小的数中选一个dp[j]最大的值+1来更新dp[i]
            {
                dp[i] = max(dp[i] , dp[j] + 1);
            }
        }
        ans = max(ans, dp[i]);
    }

    cout << ans << endl;
    return 0;
}


```



## 2.最优解做法 ： （二分优化）

* ends[i]: ends数组必定严格升序。表示长度为i+1的最长递增子序列最小结尾。

```cpp

#include <bits/stdc++.h>

using namespace std;

const int N = 5e5+10;

int a[N];
int b[N];

int find(int v , int len)
{
    int l = 1 , r = len , mid;
    while(l < r)
    {
        mid = l +  r >> 1;
        if(b[mid] > v) r = mid;
        else l = mid + 1;
    }
    return l;
}


int main()
{
    int n; cin >> n;
    for(int i = 1; i <= n; i++) cin >> a[i];

    int len = 1; b[1] = a[1];
    for(int i = 1; i <= n; i++)
    {
        if(a[i] > b[len]) b[++len] = a[i];
        else {
            int pos = find(a[i] , len);
            b[pos] = a[i];
        }
    }
    cout << len << endl;
    return 0;
}


```



## 3.合唱队形

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 110;

int a[N];

int dp1[N];
int dp2[N];

int LIS(int l,int r)
{
    int res = 0;
    for(int i = l; i <= r; i++)
    {
        dp1[i] = 1;
        for(int j = i; j >= 1; j--)
        {
            if(a[i] > a[j]) 
            {
                dp1[i] = max(dp1[i] ,dp1[j]+1);
            }
        }
        res = max(res , dp1[i]);
    }
    return res;
}

int LDS(int l,int r)
{
    int res = 0;
    for(int i = l ; i <= r; i++)
    {
        dp2[i] = 1;
        for(int j = i; j >= 1; j--)
        {
            if(a[i] < a[j]) 
            {
                dp2[i] = max(dp2[i] , dp2[j] + 1);
            }
        }
        res = max(res, dp2[i]);
    }
    return res;
}
int main()
{
    int n; cin >> n;
    for(int i = 1; i <=n; i++) cin >> a[i];
    // 计算以i结尾的最大递增子序列长度
    // 计算以i开始n结尾的最大递减子序列长度
    
    int res = -1;
    
    for(int i = 1; i <= n; i++)
    {
        memset(dp1, 0, sizeof(dp1));
        memset(dp2, 0, sizeof(dp2));
        int len = LIS(1,i) + LDS(i , n);
        res = max(res , len);
    }

    res --;
    cout << n - res ;



    return 0;
}
```

