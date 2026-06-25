># 最长上升子序列输出解
>
>## 题目背景
>
>数据点更改
>
>## 题目描述
>
>最长上升子序列输出解
>
>## 输入格式
>
>第一行输入一个整数$n$
>
>第二行输入$n$个整数
>
>## 输出格式
>
>输出字典序最小的最长上升子序列
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>10
>6 7 1 8 2 9 3 10 4 5
>```
>
>### 样例输出 #1
>
>```
>1 2 3 4 5
>```
>
>## 提示
>
>$1<=n<=100000$
>
>$1<=a_i<=10^9$

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int N = 1e6+10 , INF = 0x3f3f3f3f;

int a[N];
int b[N];
int cnt;

int pos[N]; //记录当前长度的下标;
int pre[N]; //记录当前长度下标的前驱下标

int find(int num)
{
    int l = 0 , r = cnt;
    while(l < r)
    {
        int mid = l + r>> 1;
        //找b数组中第一个大于等于num的下标
        if(b[mid] >= num) r = mid;
        else l = mid + 1;
    }
    return l;
}
void solve()
{
    int n; cin >> n;
    for(int i = 1; i <= n ; i ++ ) cin >> a[i];
    cnt = 1;
    b[0] = INT_MIN , b[1] = a[1];
    pos[1] = 1; 
    pre[1] = -1;
    for(int i = 2 ; i <= n ; i ++)
    {
        if(a[i] > b[cnt])
        {
            b[++cnt] = a[i];
            pos[cnt] = i;
            pre[i] = pos[cnt - 1];
        }
        else
        {
            int j = find(a[i]);
            b[j] = a[i]; 
            pos[j] = i;
            pre[i] = (j > 1) ? pos[j - 1] : -1;
        }   
    }

    
    vector<int> ans;
    int p = pos[cnt];
    while(p != -1)
    {
        ans.push_back(p);
        p = pre[p];
    }

    reverse(ans.begin() , ans.end());
    for(auto i : ans) cout << a[i] <<' ';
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

