# Kruskal算法

```cpp
#include <bits/stdc++.h>

using namespace std;

const int N = 5010 , M = 2e5+10;

struct edge{
    int u , v , w;
    bool operator < (const edge & a) const {return w < a.w ;}
}e[M];

int fa[N];
int cnt , ans;
int n , m;

int find(int x)
{
    if(fa[x] == x) return x;
    return fa[x] = find(fa[x]);
}

bool kruskal()
{
    for(int i = 1; i <= n; i++) fa[i] = i;
    sort(e + 1 , e + m + 1);
    for(int i = 1; i <= m; i++)
    {
        int x = find(e[i].u);
        int y = find(e[i].v);
        if(x != y)
        {
            fa[x] = y;
            ans += e[i].w;
            cnt ++;
        }
    }
    return cnt == n - 1;
}


int main()
{
    cin >> n >> m;
    for(int i = 1; i <= m; i++)
    {
        cin >> e[i].u >> e[i].v >> e[i].w;
    }

    if(kruskal()) cout << ans <<endl;
    else cout << "orz" <<endl;

    return 0;
}

```

