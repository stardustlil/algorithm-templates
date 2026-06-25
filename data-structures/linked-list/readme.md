# 1.链表

## 1.1 单链表

应用：

1.  邻接表：存储图和树。

代码：

```cpp
//数组模拟单链表
#include <iostream>
using namespace std;
const int N = 1e5+10;

/*
	head表示头节点下标
	e[i] 表示当前节点。
	ne[i]表示当前节点的next节点的下标。
	idx存储当前用到了哪个点。
*/
int head, e[N], ne[N], idx;
//初始化
void init()
{
    head = -1;  //链表为空
    idx = 0;	//当前idx可以从0号点可以分配
}

//插入：将x插入头节点
void add_to_head(int x)
{
    e[idx] = x;     //分配一个新节点，值为x。	
    ne[idx] = head; //新节点next指针指向head指向的点。	
    head = idx;		//head指向新分配的节点。
    idx ++;			//更新下一次分配的节点的位置。
}

/*把x插入下标为k的节点的后面*/
void insert(int x, int k)
{
    e[idx] = x;
    ne[idx] = ne[k];
    ne[k] = idx;
    idx ++;
}

/*单链表删除操作:
	删除下标为k的节点后面的点。
*/
void remove(int k)
{
    ne[k] = ne[ne[k]];
}


```





## 1.2 双链表

应用：

1. 优化某些问题.

```cpp
#include <iostream>
using namespace std;

const int N = 1e5;


/*双链表*/
int m;
int e[N], l[N], r[N], idx;

void init()
{
    //0表示左端点，1表示右端点
    r[0] = 1, l[1] = 0;
    idx = 2;
}

//在某个点右边插入一个新的节点
void insert_r(int k, int x)
{
    e[idx] = x;
    r[idx] = r[k];
    l[idx] = k;
    //注意下面不要写反了(先修改右边，再修改左边)
   	l[r[k]] = idx;
    r[k] = idx ++;
}

//删除节点
void remove(int k)
{
    r[l[k]] = r[k];
    l[r[k]] = l[k];   
}


```



