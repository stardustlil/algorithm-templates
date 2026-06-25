# Floyd算法

复杂度：$O(n^{3})$

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 110, INF = 0x3f3f3f3f;
//邻接矩阵初始化边权。
int d[N][N] , pre[N][N];
int n , m;

void floyd()
{
    for(int k = 1 ; k <= n; k++)
    	for(int i = 1; i <= n; i++)
            for(int j = 1; j <= n ; j++)
            {
                if(d[i][j] > d[i][k] + d[k][j])
                {
                 	pre[i][j] = k;
                    d[i][j] = d[i][k] + d[k][j];
                 }
            }
}

void path(int i , int j)
{
    if(p[i][j] == 0) return;
    int k = p[i][j];
    path(i , k);
    cout << k <<' ';
    path(k , j);
}

int main()
{
    cin >> n >> m;
    //init
    for(int i = 1; i <= n; i++)
        for(int j = 1; j <= n; j++)
        {
            if(i == j) d[i][j] = 0;
            else
            {
                d[i][j] = INF;
            }
        }
    
    
    for(int i = 1; i <= m; i++)
    {
        int x , y , w; cin >> x >> y >> w;
    	d[x][y] = w;
    }
    floyd();
    
    for(int i  =1; i <= n; i++)
    {
        for(int j = 1; j <= n; j++)
        {
            cout << d[i][j] << ' ';
        }
        cout << en
    }
    
    
    return 0;
}

```

