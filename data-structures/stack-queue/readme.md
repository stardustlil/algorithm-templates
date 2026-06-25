# 栈和队列

## 2.栈

```cpp
#include <iostream>

using namespace std;

const int N = 1e5;

int stk[N], tt;

void push(int x)
{
    stk[++ t] = x;
}

void pop()
{
    tt --;
}

bool is_empty()
{
    return !(tt > 0);
}

```



### 单调栈

应用：用O(n)的时间复杂度找到离数组中某元素最近的比它大或小的点。

```cpp
#include <iostream>

using namespace std;

const int N = 1e5;

int stk[N],tt;

/*
应用类型：给定一个数组{5,4,6,8,9,11,3,4},输出每个数的前面最近的更小的数(如果没有，返回-1)
*/
int main()
{
    int a[N] , n;
   	cin >> n;
    for(int i = 0 ; i < n; ++i) scanf("%d", &a[i]);
    //数组输入完毕
    
    //solve
    
    tt = 0; //清空栈。
    for(int i = 0; i < n; ++i)
    {
        while(tt && stk[tt] >= a[i]) tt --;
        if(tt) cout << stk[tt] <<' ';
        else cout << "-1" << ' '; 
        stk[++tt] = a[i];
    }
    
    return 0;
}


```











## 1.队列

在队尾插入元素，在队头弹出元素。

```cpp
#include <iostream>

using namespace std;

const int N = 1e5;

//hh表示队头，tt表示队尾
int q[N], hh = 0, tt = -1;

//向队尾插入一个数
void push(int x)
{
    q[++ tt] = x;
}

//弹出队头元素
void pop()
{
    hh ++;
}
//返回队头元素
int front()
{
   	return q[hh];
}
//返回队尾元素
int back()
{
    return q[tt];
}
//判断是否为空
bool is_empty()
{
    return !(hh <= tt);
}


```

### 单调队列

应用：滑动窗口。

一个长为n的序列a，一个大小为k的窗口，从左向右滑动窗口，每次滑动一个单位，求每次滑动窗口后窗口中的最大值和最小值。

```cpp
#include <iostream>

using namespace std;

const int N = 1e5+10;

/*
单调队列:1.队尾进队，出队，队头出队。
	    2.队尾出队条件:队列不空且新元素更优，队中旧元素出队。
	    3.队头出队条件:队头元素滑出窗口。
	    4.队列中存储元素下标，方便判断队头出队。
*/

int a[N] , n , k;
int q[N] , h , t;
int main()
{
    cin >> n >> k;
    for(int i = 0 ; i < n; ++i) scanf("%d", &a[i]);

    //模板
    int h = 0, t = -1;   //清空队列
    for(int i = 0; i < n; ++i)
    {
        while(h <= t && a[i] <= a[q[t]]) t--;  //新元素更优，则出队。
        q[++t] = i;							//队尾入队
        if(q[h] < i-k+1)  h++;  //若原来的队头小于窗口左边界，队头出队。
        if(i >= k - 1) cout << a[q[h]] << ' '; //使用最值。
    }

}



```

