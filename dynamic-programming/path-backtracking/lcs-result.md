>## 描述
>
>给定两个字符串str1和str2，输出两个字符串的最长公共子序列。如果最长公共子序列为空，则输出-1。
>
>### 输入描述：
>
>输出包括两行，第一行代表字符串str1，第二行代表str2。(1≤length(str1),length(str2)≤5000)(1≤*l**e**n**g**t**h*(*s**t**r*1),*l**e**n**g**t**h*(*s**t**r*2)≤5000)
>
>### 输出描述：
>
>输出一行，代表他们最长公共子序列。如果公共子序列的长度为空，则输出-1。
>
>## 示例1
>
>输入：
>
>```
>1A2C3D4B56
>B1D23CA45B6A
>```
>
>复制
>
>输出：
>
>```
>123456
>```
>
>复制
>
>说明：
>
>```
>"123456"和“12C4B6”都是最长公共子序列，任意输出一个。  
>```
>
>## 备注：
>
>```
>时间复杂度O(n∗m)O(n∗m)，空间复杂度O(n∗m)O(n∗m)。(n,m分别表示两个字符串长度)
>```



```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

const int N = 5010;
int dp[N][N];
void solve()
{
    string a , b;
    cin >> a >> b;
    a = "0" + a , b = "0" + b;
    string s;
    for(int i = 1; i < a.size() ; i ++)
    {
        for(int j = 1 ; j < b.size() ; j++)
        {
            dp[i][j] = max(dp[i - 1][j] , dp[i][j - 1]);
            if(a[i] == b[j]) dp[i][j] = max(dp[i - 1][j - 1] + 1 , dp[i][j]);
        }
    }
    int len = dp[a.size() - 1][b.size() - 1];
    int i = a.size() - 1 , j = b.size() - 1;
    if(len == 0)
    {
        cout << -1 << '\n';
    }
    while(len)
    {
        if(a[i] == b[j])s.push_back(a[i]) , len -- , i -- , j --;
        else
        {
            if(dp[i - 1][j] > dp[i][j - 1]) i -- ;
            else j --;
        }
    }
    reverse(s.begin() , s.end());
    cout << s << '\n';
    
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

