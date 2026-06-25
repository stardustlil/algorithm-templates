# DFS深度优先搜索

## 数据结构 栈

## 空间 O（h）

例一：全排列问题

```cpp
#include <iostream>

using namespace std;

const int N = 10;

int num[N];
bool vis[N];
int n;

void dfs(int u)
{
    if(u == n)
    {
        for(int i = 0; i < n; i++)
            cout << num[i] << '\t';
    }
    cout << endl;
    for(int i = 1; i <= n; i++)
    {
        if(!vis[i])
        {
            num[u] = i;
            vis[i] = true;
            dfs(u+1);
            
            //回溯
            vis[i] = false;
        }
        
    }
    
}


int main()
{
    cin >> n;
    dfs(0);
    return 0;
}
```



例二 : 八皇后问题

```cpp

/**                  pos[N]数组记录各行放的位置，
 *                  c[N]标记列
 *                  p[N]标记撇对角线
 *                  q[N]标记捺对角线
 * */


/**     DFS搜索方案
 *  1.从第1行开始放，然后尝试放第2~n行。
 *  2.对于第i行，枚举1~n列，如果第j列能放下，则记住位置，宣布占领该位置(i,j)的辐射区域，然后搜索第i+1行。
 *  3.如果第i+1行的n列均放不下，则退回第i行的状态空间，恢复现场，尝试第i行的下一列。
 *  4.如果能放满n行，说明找到一种方案，ans+=1，打印方案，接着返回上一行，继续搜索另一个合法方案，搜索完所有可能方案。
 *  5.因为是逐行逐列搜索，所以字典序一定最小。
 *
 */
#include <iostream>

using namespace std;

const int N = 30;

int n , ans;

int pos[N] , c[N] , p[N] ,q[N];

void print()
{
    if(ans <= 3)
    {
        for(int i = 1; i <= n; i++)
            cout << pos[i] <<' ';
        puts("");
    }
}

void dfs(int u)
{
    if(u > n)
    {
        //如果能够遍历到u = n+1, 说明一定有一个完整的方案，所以ans++;
        ans ++;
        print();
        return;
    }
    //枚举列数
    for(int j = 1; j <= n; j ++)
    {
        //如果j列或辐射点已经被占领，枚举下一列
        if(c[j] || p[u + j] || q[u - j + n] ) continue;
        pos[u] = j;
        //宣布占领该列和其辐射点
        c[j] = p[u + j] = q[u - j +n] = 1;
        dfs(u + 1);
        //恢复现场
        c[j] = p[u + j] = q[u - j + n] = 0;
    }

}


int main()
{
    cin >> n;
    dfs(1);
    cout << ans << endl;
    return 0;
}


```





# BFS广度优先搜索

## 数据结构 队列

## 空间 O(2^h)

例一  填涂颜色问题 

```cpp
#include <iostream>
#include <vector>
#include <queue>
using namespace std;
typedef pair<int , int> PII;
const int N = 40;

int a[N][N];
int n;
queue<PII> q;
PII mov[4] = {{0,-1},{1,0},{0,1},{-1,0}};

void print()
{
    for(int i = 1; i <= n; i ++)
    {
        for(int j = 1; j <= n ; j ++) {
            if (a[i][j] == 3) printf("0 ");
            else if (a[i][j] == 0) printf("2 ");
            else printf("%d ", a[i][j]);
        }
        printf("\n");
    }

}

void bfs(int x , int y)
{


    q.push({x , y});
    while(q.size())
    {
        PII u = q.front();
        q.pop();

        for(int i = 0; i < 4; i ++)
        {
            int o = u.first + mov[i].first;
            int p = u.second + mov[i].second;
            if(o < 0 || o > n + 1 ||  p < 0 || p > n + 1) continue;
            if(a[o][p]) continue;
            a[o][p] = 3;
            q.push({o , p});
        }
    }
}



int main()
{
    scanf("%d", &n);
    for(int  i = 0; i <= n + 1; i ++)
    {
        for(int j = 0 ; j <= n + 1; j ++)
        {
            if(i == 0 || j == 0 || i == n + 1 || j == n + 1) a[i][j] = 0;
            else scanf("%d" , &a[i][j]);
        }
    }

    bfs(0,0);
    print();

    return 0;
}










```



例二 求连通块数量

```cpp
#include <iostream>
#include <queue>
using namespace std;

typedef pair<int , int> PII;
const int N = 110;

char a[N][N];
int n , m;
int res =0;

PII mov[4] = {{-1,0},{0,-1},{1,0},{0,1}};

void bfs(int x , int y)
{

    queue<PII> q;
    q.push({x , y});
    while(q.size())
    {
        PII u = q.front();
        q.pop();

        for(int i = 0; i < 4; i ++)
        {
            int o = u.first + mov[i].first;
            int p = u.second + mov[i].second;
            if(o < 1 || o > n || p < 1 || p > m) continue;
            if(a[o][p] == '0') continue;
            a[o][p] = '0';
            q.push({o , p});
        }
    }
}


int main()
{
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; i ++)
    {
        scanf("%s" , a[i]+1);
    }



    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j ++)
        {
            if(a[i][j] != '0')
            {
                bfs(i , j);
                res ++;
            }
        }
    }

    cout << res;

    return 0;
}

```



例三 数池塘

```cpp
#include <iostream>
#include <vector>
#include <queue>

using namespace std;
typedef pair<int, int > PII;

const int N = 110;

int n , m;
char a[N][N];
int ans = 0;
PII mov[8] = {{0,-1},{1,-1},{-1,-1},{1,0},{-1,0},{-1,1},{1,1},{0,1}};


void bfs(int x , int y)
{
    queue<PII> q;
    q.push({x , y});
    while(!q.empty())
    {
           PII u =  q.front();
           q.pop();
           for(int i = 0; i < 8; i ++)
           {
               int j = u.first + mov[i].first;
               int k = u.second + mov[i].second;
               if(j < 1 || j > n || k < 1 || k > m) continue;
               if(a[j][k] == '.') continue;
               a[j][k] = '.';
               q.push({j , k});
           }


    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for(int i = 1; i <= n; i++)
    {
            scanf("%s" , a[i]+1);
    }



    for(int i = 1; i <= n; i++)
    {
        for(int j = 1; j <= m; j++)
        {
            if(a[i][j] == 'W') bfs(i, j),ans ++;

        }
    }


    cout << ans;

    return 0;
}
```

