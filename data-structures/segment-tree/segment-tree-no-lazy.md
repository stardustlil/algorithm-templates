# 常规线段树模板

```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 1e5 + 10;

int a[N];


//定义信息集：维护区间最大值与最小值
struct info
{
    int mix , mx;
};

struct node
{
    int l ,  r;
    info val;
}t[4 * N];


//子节点更新父节点
void pushup(int u)
{
    int lt = u << 1 , rt = u << 1 | 1;
    t[u].val.mx = max(t[lt].val.mx , t[rt].val.mx);
    t[u].val.mix = min(t[lt].val.mix , t[rt].val.mix);
}


//建树
void build(int u,int l , int r)
{
    t[u] = {l , r}; 
    if(l == r) 
    {
        t[u].val = {a[l] , a[l]};
        return;
    }
    int mid = l + r >> 1;
    build(u << 1 , l , mid) , build(u << 1 | 1, mid + 1 ,r);
    pushup(u);
}


//查询函数
info query(int u, int l , int r)
{
    if(t[u].l >= l && t[u].r <= r) return t[u].val;
    int mid = t[u].l + t[u].r >> 1;
    info res;
    res.mix = INT_MAX;
    res.mx = INT_MIN;
    if(l <= mid)
    {
        info lf = query(u << 1 , l , r);
        res.mx = max(res.mx , lf.mx);
        res.mix = min(res.mix , lf.mix);
    }
    if(r > mid)
    {
        info rf = query(u << 1 | 1 , l , r);
        res.mx = max(res.mx , rf.mx);
        res.mix = min(res.mix , rf.mix);  
    }
    return res;
}



//更新函数
void update(int u , int idx, int val)
{
    if(t[u].l == t[u].r) 
    {
        t[u].val.mix = val , t[u].val.mx = val;
        return;
    }
    int mid = t[u].l + t[u].r >> 1;
    if(idx <= mid)
    {
        update(u << 1 , idx , val);
    }else
    {
        update(u << 1 | 1 , idx , val);
    }
    pushup(u);
}



int n , q;
void solve() {
    cin >> n >> q;
    for(int i = 1 ; i <= n ; i ++) cin >> a[i];
    build(1 , 1 , n);
    while(q --)
    {
        int l ,  r; cin >> l >> r;
        info v = query(1 , l , r);
        cout << v.mx - v.mix << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t = 1;
    // std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}


```