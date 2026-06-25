# 分解质因数

## 试除法

**从小到大尝试 n 的所有因数** 

```cpp
void divide(int x)
{
    for(int i = 2 ; i <= n; i ++)
    {
        int s = 0;
        if(n % i == 0)
        {
            n /= i;
            s ++;
        }
        cout << i << ' ' << s << '\n'
    }
}
```

