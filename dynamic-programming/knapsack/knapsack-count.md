# [NOIP1996 提高组] 砝码称重

## 题目描述

设有 $1\mathrm{g}$、$2\mathrm{g}$、$3\mathrm{g}$、$5\mathrm{g}$、$10\mathrm{g}$、$20\mathrm{g}$ 的砝码各若干枚（其总重 $ \le 1000$），可以表示成多少种重量？

## 输入格式

输入方式：$a_1 , a_2  ,a_3 , a_4 , a_5 ,a_6$

（表示 $1\mathrm{g}$ 砝码有 $a_1$ 个，$2\mathrm{g}$ 砝码有 $a_2$ 个，$\dots$，$20\mathrm{g}$ 砝码有 $a_6$ 个）

## 输出格式

输出方式：`Total=N`

（$N$ 表示用这些砝码能称出的不同重量的个数，但不包括一个砝码也不用的情况）

## 样例 #1

### 样例输入 #1

```
1 1 0 0 0 0
```

### 样例输出 #1

```
Total=3
```

## 提示

**【题目来源】**

NOIP 1996 提高组第四题



```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 1010;

int a[7] , w[7] = {0,1,2,3,5,10,20};

int f[N];
int main()

{
    for(int i = 1; i <= 6; i++) cin >> a[i];

    //f[i] = 1表示可以称出重量i；
    f[0] = 1;

    for(int i = 1; i <= 6; i++) //枚举六种砝码
        for(int j = 1 ; j <= a[i] ; j++)
        {
            for(int k = 1000; k >= 0 ; k --)
            {
                if(f[k])//若此重量成立
                {
                    f[k + w[i]] = 1;//那么这个重量加上这个未使用的砝码的总重量也成立
                }
            }
        }

    int ans = 0;

    for(int i = 1; i <= 1000; i++)
    {
        if(f[i])
        {
            ans ++;
        }
    }
    cout <<"Total="<<ans ;

}



```

