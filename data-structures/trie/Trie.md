# 字典树

应用：查询和插入字符串。时间复杂度O(n)

```cpp
#include <iostream>
using namespace std;

char s[N];
char ch[N][26], cnt[N], idx;


//插入操作
void insert(char* s)
{
    int p = 0;
    //枚举字符串
    for(int i = 0; s[i]; ++i)
    {
        //创建字符串映射
        int j = s[i] - 'a';  //字母映射
        if(!ch[p][j]) ch[p][j] = ++idx;   //idx实际上是节点编号
        p = ch[p][j];
    }    
    cnt[p] ++;  //插入次数
}


//查询操作
int query(char* s)
{
    int p = 0;  //从根节点开始扫描
    //枚举查询字符串
    for(int i = 0; s[i] ; ++i)
    {
        int j = s[i] - 'a';
        //如果不存在，返回0;
        if(!ch[p][j]) return 0; 
    	p = ch[p][j];
    }
    //如果能走到单词的末尾，说明存在这个单词，直接返回插入次数。
   	return cnt[p];
}
```





## 例一：最大异或对

 题目：给定N个整数a0,a1,.....an，任选两个数进行异或运算，得到结果最大是多少？

### 说明

Trie存单词：26叉树，深度为最长单词的长度。

Trie存整数：10叉树，深度为10层。

Trie存二进制数：2叉树，深度为31层。

```cpp
#include <iostream>

using namespace std;

const int N = 1e5+10;

int n,a[N];
int ch[N*31][2],idx;

//插入   整数转化成二进制数后，从高位向低位创建节点
void insert(int x)
{
    int p = 0;
    for(int i = 30; i >= 0; --i)
    {
        int j = x >> i&1;   //取出整数第i位。
        if(!ch[p][j]) ch[p][j] = ++idx;
    	p = ch[p][j];
    }
}

//查询x与其他数的最大异或结果
int query(int x)
{
    int p = 0, res = 0;
    for(int i = 30; i >= 0; ++i)
    {
        int j = x >> i & 1;
        if(ch[p][!j])
        {
            res += 1 << i;   //累加位权
            p = ch[p][!j];
        }
        else p = ch[p][j];
    }
 	return res;   
}


int main()
{
    cin >> n;
    for(int i = 0; i < n; ++i)
    {
        scanf("%d",&a[i]);
        insert(a[i]);
    }
    int ans = 0;
    for(int i = 0; i < n; ++i)
    {
       ans = max(ans,query(a[i]));
    }
    cout << ans;
}



```

