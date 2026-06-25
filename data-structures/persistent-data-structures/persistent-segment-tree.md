# 主席树模版1

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using ll = long long;
using ull = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;
const int N = 4e7;

int ls[N] , rs[N] , val[N] , idx;
int root[N] , a[N];
int n , m;

void build(int &u , int l ,int r)
{
    u = ++idx;
    if(l == r) {val[u] = a[l]; return;}
    int mid = l + r >> 1;
    build(ls[u] , l , mid);
    build(rs[u] , mid + 1 , r);
}

void modify(int &u1, int u2 , int l , int r , int pos , int v)
{
    u1 = ++idx;
    ls[u1] = ls[u2] , rs[u1] = rs[u2];
    if(l == r){val[u1] = v; return;};
    int mid = l + r >> 1;
    if(pos <= mid) modify(ls[u1] , ls[u2] , l , mid , pos , v);
    else modify(rs[u1] , rs[u2] , mid + 1 , r , pos , v);
}

int query(int u , int l , int r , int pos)
{
    if(l == r)return val[u];
    int mid = l + r >> 1;
    if(pos <= mid) return query(ls[u] , l , mid , pos);
    else return query(rs[u] , mid + 1 , r , pos);
}


void solve() {
    cin >> n >> m;
    for(int i = 1; i <= n ; i ++)
    {
        cin >> a[i];
    }            
    build(root[0] , 1 , n);
    for(int i = 1; i <= m ; i ++)
    {
        int base , op , pos , v;
        cin >> base >> op;
        if(op == 1)
        {
            cin >> pos >> v;
            modify(root[i] , root[base] ,1 , n , pos , v);
        }else
        {
            cin >> pos;
            root[i] = root[base];
            cout << query(root[base] , 1 , n , pos) << endl;
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t = 1;
    //std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}
```

