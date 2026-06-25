# 质数判断

## 判断较小的数是否为质数（试除法）

```cpp
#include <bits/stdc++.h>

using namespace std;

bool isPrime(int n)
{
    if(n <= 1) return false;
    for(int i = 2; i <= n/i ; i++ )
    {
        if(n % i == 0) return false;
    }
    return true;
}

```

