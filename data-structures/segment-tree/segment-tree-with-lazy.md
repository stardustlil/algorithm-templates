# 带懒标记的线段树

```cpp
#include <bits/stdc++.h>
#define int long long
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 1e5+10;

struct node
{
    int l , r , val;
    int lazy;
}t[4 * N];
int a[N];

void pushup(int u)
{
    t[u].val = t[u << 1].val + t[u << 1 | 1].val; 
}
//懒标记下放
void pushdown(int u)
{
    if(t[u].lazy)
    {
        int lt = u << 1 , rt = u << 1 | 1;
        int lenl = t[lt].r - t[lt].l + 1;
        int lenr = t[rt].r - t[rt].l + 1;
        //懒标记下推到子节点
        t[lt].lazy += t[u].lazy;
        t[rt].lazy += t[u].lazy;
        //更新子节点区间和
        t[lt].val += t[u].lazy * lenl;
        t[rt].val += t[u].lazy * lenr;
        //懒标记清空
        t[u].lazy = 0; 
    }
}

void build(int u , int l , int r)
{
    t[u] = {l , r , 0 , 0};
    if(l == r)
    {
        t[u].val = a[l];
        return;
    }
    int mid = l + r >> 1;
    build(u << 1 , l , mid), build(u << 1 | 1 , mid + 1 ,r);
    pushup(u);
}

void update(int u , int l , int r , int val)
{
    if(t[u].l >= l && t[u].r <= r)
    {
        t[u].val += (t[u].r - t[u].l + 1)*val;
        t[u].lazy += val;
        return;
    }
    pushdown(u);
    int mid = t[u].l + t[u].r >> 1;
    if(l <= mid)
    {
        update(u << 1, l , r , val);
    }
    if(r > mid)
    {
        update(u << 1 | 1, l , r  ,val);
    }
    pushup(u);
}   

int query(int u , int l , int r)
{
    if(t[u].l >= l && t[u].r <= r) return t[u].val;
    pushdown(u);
    int mid = t[u].l + t[u].r >> 1;
    int res = 0;
    if(l <= mid)
    {
        res += query(u << 1 , l , r);
    }
    if(r > mid) 
    {
        res += query(u << 1 | 1 , l , r);
    }
    return res;
}



int n , m;
void solve() {
    cin >> n >> m;
    for(int i = 1; i <= n ; i ++) cin >> a[i];
    build(1 , 1 , n);
    while(m --)
    {
        int op , x , y , k; cin >> op;
        if(op == 1)
        {
            cin >> x >> y >> k;
            update(1 , x , y , k);
        }else
        {
            cin >> x >> y;
            cout << query(1 , x , y) << '\n'; 
        }
    }

}

signed main() {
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

# 模板2
```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 2e5 + 10;
struct node
{
    int l, r , num , z;
}t[4 * N];
string s;


void pushup(int u)
{
    t[u].num = t[u << 1].num + t[u << 1 | 1].num;
}

void pushdown(int u)
{
    if(t[u].z)
    {
        //更新节点信息
        t[u].num = t[u].r - t[u].l  + 1 - t[u].num;
        //如果不是叶子节点，懒标记下放
        if(t[u].l != t[u].r)
        {
            t[u << 1].z ^= 1;t[u << 1 | 1].z ^= 1;
        }
        //懒标记清空
        t[u].z = 0;
    }
}


void build(int u , int l , int r)
{
    t[u] = {l , r , 0 , 0};
    if(l == r)
    {
        t[u].num = s[l] == '1';
        return;
    }
    int mid = l + r >> 1;
    build(u << 1  , l , mid); 
    build(u << 1 | 1, mid + 1 , r);
    pushup(u);
}

int query(int u , int l , int r)
{
    pushdown(u);
    if(t[u].l >= l && t[u].r <= r)
    {
        return t[u].num;
    }
    int mid = t[u].l + t[u].r >> 1;
    int res = 0;
    if(l <= mid)
    {
        res += query(u << 1 , l , r);
    }
    if(r > mid)
    {
        res += query(u << 1 | 1 , l , r);
    }
    return res;
}

void update(int u , int l , int r)
{
    pushdown(u);
    if(t[u].l > r || t[u].r < l) return;
    if(t[u].l >= l && t[u].r <= r)
    {
        t[u].z ^= 1;
        pushdown(u);
        return;
    }
    update(u << 1 , l , r);
    update(u << 1 | 1 , l , r);
    pushup(u);
}
int n, m;
void solve() {
    cin >> n >> m;
    cin >> s;
    s = " " + s;  // Make the string 1-based index
    build(1, 1, n);

    while (m--) {
        int op;
        cin >> op;
        if (op == 0) {
            int l, r;
            cin >> l >> r;
            update(1, l, r);
        } else {
            int l, r;
            cin >> l >> r;
            cout << query(1, l, r) << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    while (t--) {
        solve();
    }
    return 0;
}

```

# 模板3
```cpp
#include <bits/stdc++.h>
#define int long long
#define root  t[u]
#define lt t[u << 1]
#define rt t[u << 1 | 1]
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 1e5+10;
int a[N];

struct node
{
    int l , r , sum , add;
}t[4 * N];

void pushup(int u)
{
    root.sum = lt.sum + rt.sum;
}

void pushdown(int u)
{
    if(root.add)
    {
        int lenl = lt.r - lt.l + 1 , lenr = rt.r - rt.l + 1;
        lt.add += root.add , rt.add += root.add;
        lt.sum += root.add * lenl , rt.sum += lenr * root.add;
        root.add = 0;
    }
}   

void build(int u , int l , int r)
{
    root = {l , r , 0 , 0};
    if(l == r)
    {
        root.sum = a[l];
        return;
    }
    int mid = l + r >> 1;
    build(u << 1 , l , mid);
    build(u << 1 | 1 , mid + 1 , r);  
    pushup(u);
}

int query(int u , int l , int r)
{
    if(root.l >= l && root.r <= r) return root.sum;
    pushdown(u);
    int mid = root.l + root.r >> 1;
    int res = 0;
    if(l <= mid) res += query(u << 1 , l , r);
    if(r > mid) res += query(u << 1 | 1 , l , r); 
    return res;
}

void modify(int u , int l , int r , int v)
{
    if(root.l >= l && root.r <= r)
    {
        root.sum += v * (root.r - root.l + 1);
        root.add += v;
        return;
    }
    pushdown(u);
    int mid = root.l + root.r >> 1;
    if(l <= mid) modify(u << 1 , l , r , v);
    if(r > mid) modify(u << 1 | 1 , l , r , v); 
    pushup(u);
}

int n , m;
void solve() {
    cin >> n >> m;
    for(int i = 1; i <= n ; i ++) cin >> a[i];
    build(1 , 1 , n);
    while(m --)
    {   
        char op ;
        int l , r , v;
        cin >> op;
        if(op == 'Q')
        {
            cin >> l >> r;
            cout << query(1 , l , r) << '\n';
        }else
        {
            cin >> l >> r >> v;
            modify(1 , l , r , v);
        }
    }
}

signed main() {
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

# 复杂懒标记线段树模板
```cpp
#include <bits/stdc++.h>
#define root t[u]
#define lt t[u << 1]
#define rt t[u << 1 | 1]
using namespace std;

const int N = 1e5 + 10;

int a[N];
struct node {
    int l, r, v;
    int s1, e1, mid1; // 连续1的前缀、后缀、最大
    int s0, e0, mid0; // 连续0的前缀、后缀、最大
    bool reverse;     // 翻转标记
    int reset;        // 0-无 1-置0 2-置1
} t[N << 2];

void push_up(node& fa, const node& l, const node& r) {
    // 合并左右子树信息
    int len_l = l.r - l.l + 1;
    int len_r = r.r - r.l + 1;
    
    // 处理连续1
    fa.s1 = (l.s1 == len_l) ? len_l + r.s1 : l.s1;
    fa.e1 = (r.e1 == len_r) ? len_r + l.e1 : r.e1;
    fa.mid1 = max({l.mid1, r.mid1, l.e1 + r.s1});
    
    // 处理连续0
    fa.s0 = (l.s0 == len_l) ? len_l + r.s0 : l.s0;
    fa.e0 = (r.e0 == len_r) ? len_r + l.e0 : r.e0;
    fa.mid0 = max({l.mid0, r.mid0, l.e0 + r.s0});
    
    fa.v = l.v + r.v;
}

void push_up(int u) {
    push_up(root, lt, rt);
}

void apply_reset(int u, int op) {
    int len = root.r - root.l + 1;
    if (op == 1) { // 置0
        root.v = 0;
        root.s1 = root.e1 = root.mid1 = 0;
        root.s0 = root.e0 = root.mid0 = len;
        root.reset = 1;
        root.reverse = false;
    } else if (op == 2) { // 置1
        root.v = len;
        root.s1 = root.e1 = root.mid1 = len;
        root.s0 = root.e0 = root.mid0 = 0;
        root.reset = 2;
        root.reverse = false;
    }
}

void apply_reverse(int u) {
    int len = root.r - root.l + 1;
    root.v = len - root.v;
    swap(root.s0, root.s1);
    swap(root.e0, root.e1);
    swap(root.mid0, root.mid1);
    root.reverse ^= 1;
}

void push_down(int u) {
    if (root.reset) {
        apply_reset(u << 1, root.reset);
        apply_reset(u << 1 | 1, root.reset);
        root.reset = 0;
    }
    if (root.reverse) {
        apply_reverse(u << 1);
        apply_reverse(u << 1 | 1);
        root.reverse = false;
    }
}

void build(int u, int l, int r) {
    root.l = l;
    root.r = r;
    root.reset = 0;
    root.reverse = false;
    
    if (l == r) {
        root.v = a[l];
        root.s1 = root.e1 = root.mid1 = a[l];
        root.s0 = root.e0 = root.mid0 = !a[l];
        return;
    }
    
    int mid = (l + r) >> 1;
    build(u << 1, l, mid);
    build(u << 1 | 1, mid + 1, r);
    push_up(u);
}

void update(int u, int l, int r, int op) {
    if (root.l > r || root.r < l) return;
    if (l <= root.l && root.r <= r) {
        if (op <= 2) { // 覆盖操作
            apply_reset(u, op);
        } else { // 翻转操作
            apply_reverse(u);
        }
        return;
    }
    
    push_down(u);
    update(u << 1, l, r, op);
    update(u << 1 | 1, l, r, op);
    push_up(u);
}

node query(int u, int l, int r) {
    if (l <= root.l && root.r <= r) return root;
    
    push_down(u);
    int mid = (root.l + root.r) >> 1;
    
    if (r <= mid) return query(u << 1, l, r);
    if (l > mid) return query(u << 1 | 1, l, r);
    
    node left = query(u << 1, l, r);
    node right = query(u << 1 | 1, l, r);
    node res;
    res.l = left.l;
    res.r = right.r;
    push_up(res, left, right);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    build(1, 1, n);
    
    while (m--) {
        int op, l, r;
        cin >> op >> l >> r;
        l++, r++; // 输入下标从0开始转为1开始
        
        if (op == 0) {       // 置0
            update(1, l, r, 1);
        } else if (op == 1) { // 置1
            update(1, l, r, 2);
        } else if (op == 2) { // 翻转
            update(1, l, r, 3);
        } else {
            node res = query(1, l, r);
            if (op == 3) {   // 查询1的数量
                cout << res.v << '\n';
            } else {         // 查询最长连续1
                cout << max({res.s1, res.e1, res.mid1}) << '\n';
            }
        }
    }
    
    return 0;
}
```

# 懒标记封装

```cpp
#include <bits/stdc++.h>
#define int long long
#define root t[u] 
#define lt t[u << 1] 
#define rt t[u << 1 | 1]
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 1e6+10;
int a[N];


struct node
{
    int l , r , mx , add , assign;
    bool st;
}t[N << 2];


void up(int u)
{
    root.mx = max(lt.mx , rt.mx);
}

void build(int u , int l , int r)
{
    root = {l , r , 0 , 0 , 0 , false};
    if(l == r)
    {
        root.mx = a[l];
        return;
    }
    int mid = l + r >> 1;
    build(u << 1 , l , mid);
    build(u << 1 | 1 , mid + 1, r);
    up(u);
}

void lazyadd(int u , int v)
{
    if(root.st)
    {
        root.assign += v;
        root.mx = root.assign;
    }else
    {
        root.mx += v;
        root.add += v;
    }
}

void lazyassign(int u , int v)
{
    root.mx = v;
    root.assign = v;
    root.add = 0;
    root.st = true;
}

void down(int u)
{
    if(root.st)
    {
        lazyassign(u << 1 , root.assign);
        lazyassign(u << 1 | 1 , root.assign);
        root.st = 0;
    }
    if(root.add)
    {
        lazyadd(u << 1 , root.add);
        lazyadd(u << 1 | 1, root.add);
        root.add = 0;
    }
}

void modify(int u , int l  ,int r , int v)
{
    if(root.l >= l && root.r <= r)
    {
        lazyassign(u , v);
        return;
    }
    down(u);
    int mid = root.l + root.r >> 1;
    if(l <= mid) modify(u << 1 , l , r , v);
    if(r > mid) modify(u << 1 | 1 , l , r , v);
    up(u);
}

void pluss(int u , int l , int r , int v)
{
    if(root.l >= l && root.r <= r)
    {
        lazyadd(u , v);
        return;
    }
    down(u);
    int mid = root.l + root.r >> 1;
    if(l <= mid) pluss(u << 1 , l , r , v);
    if(r > mid)  pluss(u << 1 | 1 , l , r,  v);
    up(u);
}

int query(int u , int l , int r)
{
    if(root.l >= l && root.r <= r)
    {
        return root.mx;
    }
    down(u);
    int mid = root.l + root.r >> 1;
    int res = LONG_LONG_MIN;
    if(l <= mid)  res = max(res , query(u << 1 , l , r));
    if(r > mid) res = max(res , query(u << 1 | 1 , l , r));
    return res;
}

int n , q;
void solve() {
    cin >> n >> q;
    for(int i = 1;  i<= n ; i ++) cin >> a[i];
    build(1 , 1 , n);
    while(q --)
    {
        int op , l , r , v;
        cin  >> op;
        if(op == 1)
        {
            cin >> l >> r >> v;
            modify(1 , l , r , v);
        }else if(op == 2)
        {
            cin >> l >> r >> v;
            pluss(1 , l , r , v);
        }else
        {
            cin >> l >> r;
            cout << query(1 , l , r) << '\n';
        }
    }

}

 main() {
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

