## 动态开点线段树

**注意down操作中如果节点不存在，要先动态开点。**

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using ll = long long;
using ull = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;
const int N = 8e4;

int ls[N] , rs[N];
ll sum[N];
ll tag[N];
int idx, n , m;

void up(int u)
{
    sum[u] = sum[ls[u]] + sum[rs[u]];
}
void down(int u , int l , int r)
{
    if(tag[u])
    {
        if(!ls[u]) ls[u] = ++idx;
        if(!rs[u]) rs[u] = ++idx;
        int mid = l + r >> 1;
        sum[ls[u]] += 1LL*(mid - l + 1) * tag[u];
        sum[rs[u]] += 1LL*(r - mid) * tag[u];
        tag[ls[u]] += tag[u];
        tag[rs[u]] += tag[u];
        tag[u] = 0;
    }
}


void add(int &u , int l , int r , int x , int y, int v)
{
    if(!u) u = ++idx;
    if(l >= x && r <= y)
    {
        sum[u] += 1LL*(r - l + 1)*v;
        tag[u] += v;
        return;
    }
    down(u , l , r);
    int mid = l + r >> 1;
    if(x <= mid) add(ls[u] , l , mid , x , y , v);
    if(y > mid)  add(rs[u] , mid + 1 , r , x , y , v);
    up(u);
}

ll query(int u , int l ,int r , int x , int y)
{
    if(!u) return 0;
    if(l >= x && r <= y) return sum[u];
    down(u , l, r);
    ll res = 0;
    int mid = l + r >> 1;
    if(x <= mid) res += query(ls[u] , l , mid , x , y);
    if(y > mid) res += query(rs[u] , mid + 1 , r , x , y);
    return res;
}

void solve() {   
    cin >> n >> m;
    int root = 0;
    while(m --)
    {
        int op; cin >> op;
        if(op == 1)
        {
            int l , r , k;  cin >> l >> r >> k;
            add(root ,1 , n , l , r , k);
        }else
        {
            int l ,r;   cin >> l >> r;
            cout << query(root , 1 , n , l , r) << endl;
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

