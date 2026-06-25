# STL库

通用

1. x.size()
2. x.empty()

## 1.vector && pair      

变长数组

每次长度不够时，数组长度乘以2.

1. v.clear() 清空
2. v.front()  返回第一个数
3. v.back()  返回最后一个数
4. v.push_back() 在后面添加一个数
5. v.pop_back()   删除最后面的数  
6. 支持比较运算,按字典序比较

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstring>

using namespace std;

int main()
{	
	vector<int> a;
    for(int i = 0; i <10; ++i) a.push_back(i);
    
    //遍历方式
    for(auto i = a.begin(); i != a.end(); i++) cout << *i <<' '; 
   	
    //支持比较运算
    
    
    
    return 0;
}

```

二元组 pair

1. p.first  取第一个元素
2. p.secon 取第二个元素
3. 支持比较运算,  first为第一关键字,second为第二关键字

```cpp
#include <iostream>
#include <pair>
using namespace std;

int main()
{
 	pair<int , int> p;
    
    
    
    return 0;
}
```

## 2.string 

1. s.substr(int start, int len) 返回一个字串 , 参数：起始位置，长度
2. s.c_str()     返回一个字符数组的起始地址

```cpp
int main()
{
    string a = "lx";
    a += "666";
    
    cout << a.substr(1,a.size()-1);
    printf("%s\n", a.c_str());
    
    return 0;
}


```



## 3.queue

1. push()
2. pop()
3. front()
4. back()

```cpp
int main()
{
    queue<int> a;
 	for(int i = 0; i< n; i++) a.push(i);
    
    return 0;
}
```



## 4.priorty_queue

默认是大根堆

1. push()
2. top() 返回堆顶
3. pop() 弹出堆顶

```cpp
int main()
{
    //定义一个大根堆
    priority_queue<int> heap1;
    //定义一个小根堆
    priority_queue<int , vector<int> , greater<int >> heap2;
        
}

```

## 5.stack

1. push()
2. pop()
3. top()

```cpp
int main()
{
    stack<int> s;
    s.push(1);
    s.pop();
    
    return 0;
}


```



## 6.deque

双端队列   缺点：速度慢一点

1. dq.clear() 清空
2. dq.front)()
3. dq.back)()
4. dq.push_back()
5. dq.pop_back()
6. dq.push_front()
7. dq.pop_front()

## 7.set/multiset

基于平衡树,动态维护一个有序序列

set 不允许有重复元素

multiset 允许重复元素

1. s.clear()

2. insert()

3. find()  

4. count() 返回某一个数的个数

5. erase()  输入一个x，删除所有x的节点，输入迭代器，删除迭代器。

6. lower_bound()  返回大于等于x的最小的迭代器。

7. upper_bound() 返回大于x的最小的迭代器。

   

## 9.map/multimap

基于平衡树,动态维护一个有序序列

1. insert()  插入的是一个pair
2. erase()  输入的参数是pair或迭代器
3. find()
4. lower_bound()/upper_bound()

```cpp
int main()
{
    map<string, int> a;
    //插入
    a["lx"] = 666;
    //查找  时间复杂度为O(log n)
    cout << a["lx"] << endl;
    
    
    return 0;
}


```

## 10.unordered_set

## 11.unorderd_map

## 12.unordered_mulitiset

## 13.unordered_multimap

与上面类似，内部无须，时间复杂度大多为O（1），不支持lower_bound/upper_bound。

## 14.bitset

压位

每一个字节可以存八位，比bool数组省八倍内存。

支持所有位操作符

1. count() 返回有多少个1
2. any()判断是否至少有一个1
3. none() 判断是否全为0
4. set() 把所有位置1 ，set( k , v) 把第k位变成v。
5. reset() 把所有位置0
6. flip() 所有位取反, flip(k) 第k位取反

```cpp
int main()
{
    bitset<1000> s;
    
    
    return 0;
}


```







