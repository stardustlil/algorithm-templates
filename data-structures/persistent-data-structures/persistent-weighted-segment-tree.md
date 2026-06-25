# 查询区间第k小

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using ll = long long;
using ull = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;
const int N = 2e5*20;

int ls[N] , rs[N] , sum[N] , idx , root[N];
int n , m;

void build(int &u1 , int l , int r)
{
    u1 = ++idx;
    sum[u1] = 0;
    if(l == r)return;
    int mid = l + r >> 1;
    build(ls[u1] , l , mid);
    build(rs[u1] , mid + 1 , r);
}


void insert(int &u1 , int u2 ,int l ,int r , int pos)
{
    u1 = ++idx;
    ls[u1] = ls[u2] , rs[u1] = rs[u2] , sum[u1] = sum[u2] + 1;
    if(l == r) return;
    int mid = l + r >> 1;
    if(pos <= mid) insert(ls[u1] , ls[u2] , l , mid , pos);
    else insert(rs[u1] , rs[u2] , mid + 1 , r , pos);
}

int query(int u1 , int u2 , int l , int r , int k)
{
    if(l == r)  return l;
    int s = sum[ls[u2]] - sum[ls[u1]];
    int mid = l + r >> 1;
    if(k <= s) return query(ls[u1] , ls[u2] , l , mid , k);
    else return query(rs[u1] , rs[u2] , mid + 1 ,r , k - s);
}


void solve() {
    cin >> n >> m;
    vector<int>a(n + 1, 0) , b(n + 1, 0);
    for(int i = 1; i <= n ; i ++)
    {
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b.begin() + 1 , b.end());
    int sz = unique(b.begin() + 1, b.end()) - b.begin() - 1;
    build(root[0] , 1 , sz);
    for(int i = 1 ; i <= n ; i ++)
    {
        int x = lower_bound(b.begin() + 1, b.begin() + sz + 1 , a[i]) - b.begin();
        insert(root[i] , root[i - 1] , 1 , sz , x);
    }
    while(m --)
    {
        int l, r , k;   cin >> l >> r >> k;
        int pos = query(root[l - 1] , root[r] , 1 , sz, k);
        cout << b[pos] << endl;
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



