```cpp
#include <iostream>

using namespace std;

const int N = 1e6+10;

char s1[N] , s2[N];
int ne[N];


void nextArray(char *s2,int l2)
{
    if(l2 == 1)
    {
        ne[0] = -1;
        return;
    }
    //如果s2长度大于1,前两个位置为 -1 , 0;
    ne[0] = -1, ne[1] = 0;
    // i 表示当前要求next值的位置， cn表示和前一个字符对比的下标
    int i = 2 , cn = 0;
    while( i  < l2)
    {
        if(s2[i - 1] == s2[cn]) ne[i ++ ] = ++cn;
        else if(cn > 0) cn = ne[cn];   //如果i前一个位置与当前cn不匹配，cn跳到ne[cn]中。
        else ne[i ++] = 0;    //如果跳到cn = 0,说明没有前后缀相等。
    }
}

int find(char * s1, char * s2, int l1, int l2)
{	int x = 0, y = 0;
 	//x , y 分别为 串1匹配位置， 串2匹配位置。
 	nextArray(s2 , l2); //生成next[]数组
 	while(x < l1 && y < l2)
    {
        if(s1[x] == s2[y]) x++, y ++;
        else if( y == 0) x ++;  //如果s2匹配到终点,从s1的下一个位置匹配。
        else y = ne[y];
    }
 	return y == l2 ? x - y : -1;
}




int main()
{
    int l1, l2 ;  //匹配串和模式串长度
    cin >> l1  >> l2;
    //输入操作
    cin >> s1 >> s2;

    cout << find(s1, s2, l1 ,l2) << endl;
}

```

```cpp

#include <iostream>

using namespace std;

const int N = 1e5+10;

char s1[N], s2[N];
int ne[N], l1 , l2;

void nextArray(char *s2, int l2)
{
    if(l2 == 1)
    {
        ne[0] = -1;
        return;
    }
    ne[0] = -1 , ne[1] = 0;
    int i = 2, cn = 0;
    while(i < l2)
    {
        if(s2[i-1] == s2[cn]) ne[i ++] = ++cn;
        else if(cn > 0) cn = ne[cn];
        else ne[i ++] = 0;
    }
}

int find(char* s1, char* s2, int l1, int l2)
{
    int x = 0, y = 0;
    nextArray(s2 ,l2);
    while(x < l1 && y < l2)
    {
     	if(s1[x] == s2[y]) x++ , y++;
        else if(y == 0) x ++;
        else y = ne[y];
    }
    return y == l2 ? x - y : -1;
}

int main()
{
    int l1, l2;
    cin >> l1 >> l2;
    
    cin >> s1 >> s2;
    
    cout << find(s1, s2, l1, l2) << endl;
   
    return 0;
}
    
    

```

## 封装kmp

```cpp
//kmp
#include <bits/stdc++.h>
using namespace std;

void kmp(string s , string p)
{
	//从下标1开始
	int n1 = s.size() , n2 = p.size();
	s = "#" + s;
	p = "#" + p;
	//求ne数组
	vector<int>ne(n2 + 1 , 0);
	ne[1] = 0;
	for(int i = 2 , j = 0 ; i <= n2 ; i ++)
	{
		while(j && p[j + 1] != p[i]) j = ne[j]; 
		if(p[j + 1] == p[i]) j ++;
		ne[i] = j;
	}
	//开始匹配
	for(int i = 1 , j = 0; i <= n1 ; i ++)
	{
		while(j && s[i] != p[j + 1])j = ne[j];
		if(s[i] == p[j + 1]) j ++;
		if(j == n2) //匹配完成
		{
			cout << i - n2 + 1 << '\n';
		}
	}
	for(int i = 1;  i<= n2 ; i ++)
	{
		cout << ne[i] << ' ';
	}
}


void solve()
{
	string s , p;	cin >> s >> p;
	kmp(s , p);
	
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	solve();
	return 0;
}
```

