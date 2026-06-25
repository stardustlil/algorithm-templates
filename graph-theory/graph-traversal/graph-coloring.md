>链接：https://ac.nowcoder.com/acm/contest/98242/D
>来源：牛客网
>
>
>
>## 题目描述                    
>
>​	在lzlzlz的花园里有nnn朵花，每朵花都有自己的颜色cic_ici，在以后的mmm天里，他每天都会观察两朵花iii和jjj，但他有强迫症，如果两朵花的颜色不同，他会生气。
>
>​	你需要挑选最少数量的花，依次将他们重新染色，使得lzlzlz不会生气。输出最少的需要重新染色的花的数量。
>
>## 输入描述:
>
>```
>第一行包括两个整数nnn，mmm(2≤n≤2∗105,1≤m≤2∗1052 \leq n \leq 2 *10^{5}, 1 \leq m \leq 2 *10^{5}2≤n≤2∗105,1≤m≤2∗105)表示花的总数和天数 
>第二行包括n个整数cic_ici(1≤ci≤n1 \leq c_i  \leq n1≤ci≤n)，表示每朵花的颜色  
>后面mmm行，每行包括两个不同的整数i,ji,ji,j(1≤i,j≤n1 \leq i,j \leq n1≤i,j≤n)，表示lzlzlz每天要观察的花的序号
>```
>
>## 输出描述:
>
>```
>输出一个整数表示最小染色次数
>```
>
>​                            示例1                        
>
>## 输入
>
>[复制](javascript:void(0);)
>
>```
>4 2
>1 2 3 4
>1 2
>3 4
>```
>
>## 输出
>
>[复制](javascript:void(0);)
>
>```
>2
>```
>
>





```cpp
#include <bits/stdc++.h>

using namespace std;
const int N = 1e5 + 10 , M = 1e5 + 10;

vector<int> g[N];
int a[N];
int n , m;
int main()
{
    cin >> n >> m;
    for(int i = 1 ; i <= n; i++) cin >> a[i];
    for(int i = 1 ; i <= m ; i++)
    {
        int u , v; cin >> u >> v;
        g[u].push_back(v);
    }
    
    return 0;
}


```

