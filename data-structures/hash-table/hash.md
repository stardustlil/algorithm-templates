# 哈希表

## 操作

1. 添加
2. 查找

作用：把庞大的值域映射到小的范围。

例题：维护一个集合，



## 存储

### 开放寻址法





### 拉链法

1. 开一个一维数组存储所有哈希值。
2. 如果两个数据冲突，用一条链存储所有的冲突的数。

```cpp
#include <iostream>

using namespace std;
//槽的大小 ，一般取质数
const int N = 100003;

int h[N] , e[N], ne[N], idx;

void insert(int x)
{
    //哈希函数
    int k  = (x % N + N) % N;
    e[idx] = x, ne[idx] = h[k] , h[k] = idx , idx ++;
}


int main()
{
    int n; cin >> n;
    
    while(n --)
    {
     	char op[2];
    	int x；
        scanf("%s%d",op,&x);
        
        if(*op == 'I') insert(x);
        else
        {
            if(find(x)) cout << "Yes" << endl;
            else cout << "No" << endl;
        }
        
    }
}

```





## 字符串哈希方式

