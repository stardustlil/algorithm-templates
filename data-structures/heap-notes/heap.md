# 堆（小根堆）

用数组模拟一个堆

## 存储

x = 1 为根节点， 左儿子：2x。右儿子：2x+1。

## 操作

1. 插入。
2. 求集合中最小值。
3. 删除最小值。
4. 删除任意一个元素。
5. 修改任意一个元素。

### 1.下滤

每次与左右孩子节点比较。

```cpp
void down(int u)
{
    int v = u;
    if(u*2 <= cnt && h[u*2] < h[v]) v = u*2;
    if(u*2+1 <= cnt && h[u*2+1]<h[v]) v = u*2=1;
    if(u != v) swap(h[u], h[v]), down(v);
}


```

### 2.上滤

每次与父节点比较，如果满足次序，与父节点交换。

```cpp
 void up(int u)
 {
     if(u/2 && h[u/2] > h[u]) swap(h[u], h[u/2]) , up(u/2);
 }
```

### 插入

```cpp
void push(int x)
{
    h[++cnt] = x;
    up(cnt);
}
```

### 求最小值

```cpp
h[1]
```

### 删除最小值

```cpp
void pop()
{
    h[1] = h[cnt --];
    down(1);
}
```

### 删除任意一个元素

```cpp
heap[k] = hea[cnt];
cnt --;
down(k);
up(k);
```

### 修改任意一个元素

```cpp
heap[k] = x;
down(k);
up(k);
```

### 建堆

1. 从堆尾插入 时间复杂度为O   (n log n). 

2. 从第二层非叶子节点开始下滤O(n).

   ```cpp
   for(int i = n / 2; i; i--) down(i);
   ```

   

  ## 代码

```cpp
/*
	题目：输出一个长度为n的整数数列，从小到大输出前m小的数。  
	（堆排序）
*/


#include <iostream>

using namespace std;

const int N = 1e5+10;

int h[N], cnt;

void down(int i)
{
    int v = i;
    if(i*2 <= cnt && h[i*2] < h[v]) v = i * 2;
    if(i*2+1 <= cnt && h[i*2+1] < h[v]) v = i*2 +1;
    if(i != v) swap(h[i] , h[v]), down(v);
}


void pop()
{
    h[1] = h[cnt --];
    down(1);
}

int main()
{
    int n, m ; cin >> n >> m;

    for(int i = 1; i <= n; ++i) scanf("%d",&h[i]);
    cnt = n;

    for(int i = n/2; i; i--) down(i);

    while(m --)
    {
        cout << h[1] << ' ';
        pop();
    }

    return 0;
}


```

