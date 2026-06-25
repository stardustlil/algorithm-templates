# 遍历矩阵对角线

## 1.遍历矩阵正对角线和反对角线

```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 800;

int n , m;
int a[N][N];

void printdg(int a[N][N] , int  n , int m)
{
 	// 令 k = m + i - j;
    for(int k = 1 ; k <= n + m - 1 ; k ++)
    {
        //枚举j  j = m - k + i;
        int min_j = max(1 , m - k + 1); //i == 1
        int max_j = min(m , m + n - k);	//i == n;
        for(int j = min_j ; j <= max_j ; j ++)
        {
            int i = j - m + k;
            cout << a[i][j] <<' ';
        }
        cout << '\n';
    }
    
}

void printudg(int a[N][N] , int n , int m)
{
    //令k = i+ j - 1;
    for(int k = 1 ; k <= n + m - 1; k ++)
    {
        // j = k - i + 1;
        int min_j = max(1 , k - n + 1);
        int max_j = min(m , k);
        for(int j = min_j ; j <= max_j ; j ++)
        {
            int i = k + 1 - j;
            cout << a[i][j] << ' ';
        }
        cout << '\n';
    }
}


void solve() {
    cin >>n >> m;
    //输入
    for(int i = 1; i <= n ; i ++)
    {
        for(int j = 1 ; j <= m ; j ++)
        {
            cin >> a[i][j];
        }
    }
	
   	printdg( a , n , m);
    cout << endl;
    printudg(a , n , m);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t = 1;
    // std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```

