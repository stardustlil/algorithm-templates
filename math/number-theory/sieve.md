# 筛质数的方法

## 1.埃氏筛法

* 从小到大枚举每个数
* 如果当前数没被划掉，则必定是质数，记录该质数
* 枚举当前质数的倍数，一定是合数，划掉和数

```cpp
#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
    
const int N = 1e8 + 10;

ll vis[N]; //标记数组，标记合数

ll prime[N]; //记录质数

ll cnt ; //质数个数

void findQ(ll n)
{
    for(ll i = 2 ; i <= n; i ++)
    {
        if(!vis[i])
        {
            prime[++cnt] = i;
            for(ll j = i * i; j <= n; j += i)
            {
                vis[j] = 1;
            }
        }
    }
}


int main()
{
    int n;  cin >> n;
	
    findQ(n);
    
    for(int i = 1; i <= cnt; i ++)
    {
        cout << prime[i] << ' ';
    }
    
    return 0;
}

```





## 2.线性筛法    

* 从小到大枚举每个数
* 当前数没被标记，该数为质数，记录该数



```cpp
#include <iostream>
using namespace std;

const int N = 1e8+10;

int n;
int cnt;
int vis[N];

int prim[N];

void get_prime(int n)
{
    for(int i = 2; i <= n; i++)
    {
        if(!vis[i]) prim[++cnt] = i;
        for(int j = 1; 1ll * i * prim[j] <= n; j++)
        {
            vis[i * prim[j]] = 1;
            if(i % prim[j] == 0) break;
        }
    }

}


int main()
{
    cin >> n ;
    int q; cin >> q;
    get_prime(n);
    while(q --)
    {
        int t; cin >> t;
        cout << prim[t] << endl;
    }

    return 0;
}

```



​	
