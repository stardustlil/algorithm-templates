# 乘法逆元

## 定义

若同余方程满足
$$
ax \equiv 1 \pmod{p}
$$
称  $ x $ 为 $a\mod{p}$ 的**逆元**，记作 $a^{-1}$。

## 方法

### 1.快速幂法

**证明：**

若 $p$ 是质数，且 $p $ 与 $a$ 互质：

因为				 $ax \equiv 1\pmod{p}$ 

根据**费马小定理**：	$a^{p - 1} \equiv 1 \pmod{p}$

所以				$ax \equiv a^{p - 1} \pmod{p}$

​					$x \equiv a^{p - 2} \pmod{p}$

**代码实现**

```cpp
int qpow(ll a , int b)
{
	int res = 1;
    while(b)
    {
		if(b & 1) res = res * a % p;
        a = a * a % p;
        b >>= 1;
    }
    return res;
}
```



### 2.逆元的线性递推

对于 1 ~ n 的每个数字，可以采用递推的方式求逆元，时间复杂度为 $O(n)$。

**方法：**

令  $i^{-1}$  表示 $i\mod{p}$ 意义下的逆元。

有公式：
$$
i^{-1} \equiv 
\begin{cases}
1, &\text{if }{i = 1}, \\
-{\lfloor{\frac{i}{p}}\rfloor (p \mod{i})}^{-1} &\text{otherwise.} 
\end{cases}\pmod{p}
$$
**代码实现**

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 3e6+10;

int inv[N];
int n , p;
int main()
{
    cin >> n >>p;
	inv[1] = 1;
    cout << inv[1] <<'\n';
    for(int i = 2 ; i <= n ; i ++)
    {
		inv[i] = (ll)(p - p / i)*(inv[p%i])%p;
        cout << inv[i] <<'\n';
    }
 	return 0;   
}

```

### 3.阶乘逆元的线性递推

阶乘逆元也是有线性递推公式的。

令 $f(i)$ 为 $i！$ 的逆元，

有						$ f(i - 1) = f(i) \times i \mod{p}$ ，

所以只需要求出最大的阶乘逆元，便可以递推出所有逆元。

**代码实现**

```cpp
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 4e5+10, MOD = 1e9+7;

ll fac[N + 1] , inv[N + 1];
ll qpow(ll a , int b)
{
	ll res = 1;
    while(b)
    {
		if(b & 1) res = res * a % MOD;
        a = a * a % MOD;
		b >>= 1;
    }
    return res;
}
//预处理
void init()
{
	fac[0] = 1;
    for(int i = 1 ; i <= N ; i ++)
    {
        fac[i] = fac[i - 1] * i % MOD;
    }
    inv[N] = qpow(fac[N] , MOD - 2);
    for(int i = N - 1; i >= 0 ; i --)
    {
     	inv[i] = inv[i + 1] * (i + 1) % MOD;   
    }
}
//求组合数
ll C(int n , int m)
{
	if(n < m) return 0;
    return fac[n] * inv[m] % MOD * inv[n - m] % MOD;
}

void solve()
{
    int n;  cin >> n;
    ll res = 0;
    for(int i = 0 ; i <= n ; i ++)
    {
        int num;    cin >> num;
        res = (res + C(num + i , i + 1))%MOD;
    }
    cout << res << '\n';
}


int main()
{
    int t = 1;    
    init();
    while(t --)solve();
    return 0;
}

```



