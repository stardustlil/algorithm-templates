```cpp
#include <bits/stdc++.h>
// #define int long long
#define root t[u]
#define lt t[u<<1]
#define rt t[u<<1|1]
using namespace std;
const int N = 1e5+10;

int n , m , r , MOD;
vector<int>g[N];
int a[N];
int dep[N] , siz[N] , son[N] , fa[N] , top[N];
int dfn[N] , mp[N] , idx;

void dfs1(int u , int f){
	fa[u] = f , dep[u] = dep[f] + 1 , siz[u] = 1;
	for(int v : g[u]){
		if(v == f) continue;
		dfs1(v , u);
		siz[u] += siz[v];
		if(siz[v] > siz[son[u]]) son[u] = v;
	}	
}

void dfs2(int u , int t){
	top[u] = t , dfn[u] = ++idx , mp[idx] = u;
	if(son[u]) dfs2(son[u] , t);
	for(int v : g[u]){
		if(v == son[u ] || v == fa[u]) continue;
		dfs2(v , v);
	}
}

struct node{
	int l , r , s , add;
}t[N << 2];

void up(int u){
	root.s = (lt.s + rt.s) % MOD;
}

void build(int u , int l , int r){
	t[u] = {l , r};
	if(l == r){
		t[u].s = a[mp[l]]%MOD;
		return;
	}
	int mid = l + r >> 1;
	build(u << 1 , l , mid);
	build(u << 1 | 1 , mid+1 , r);
	up(u);
}

void down(int u){
	int add = root.add;
	if(add){
		int lenl = lt.r - lt.l + 1 , lenr = rt.r - rt.l + 1;
		lt.s = (lt.s + lenl * add%MOD)%MOD , rt.s = (rt.s + lenr * add%MOD)%MOD;
		lt.add = (lt.add + add)%MOD , rt.add = (rt.add + add)%MOD;
		root.add = 0;
	}
}

void modify(int u , int l , int r , int v){
	if(root.l >= l && root.r <= r){
		root.s = (root.s + v*(root.r-root.l+1)%MOD)%MOD;
		root.add = (root.add + v)%MOD;
		return;
	}	
	down(u);
	int mid = root.l + root.r >> 1;
	if(l <= mid) modify(u << 1 , l , r , v);
	if(r > mid) modify(u << 1 | 1 , l , r  , v);
	up(u);
}

int query(int u , int l , int r){
	if(root.l >= l && root.r <= r) return root.s;
	down(u);
	int mid = root.l + root.r >> 1;
	int res = 0;
	if(l <= mid) res = (res + query(u << 1 , l , r))%MOD; 
	if(r > mid) res = (res + query(u << 1 | 1 , l , r))%MOD;
	return res;
}


//以u为子树加x
void add1(int u , int x){
	modify(1 , dfn[u] , dfn[u] + siz[u] - 1 , x);
}

//路径u，v加x
void add2(int u ,int v , int x){
	while(top[u] != top[v]){
		if(dep[top[u]] < dep[top[v]]) swap(u , v);
		modify(1 , dfn[top[u]] , dfn[u] , x);
		u = fa[top[u]];
	}
	if(dep[u] < dep[v]) swap(u , v);
	modify(1 , dfn[v] , dfn[u] , x);
}

int query1(int u){
	return query(1 , dfn[u] , dfn[u] + siz[u] - 1);
}

int query2(int u , int v){
	int res = 0;
	while(top[u] != top[v]){
		if(dep[top[u]] < dep[top[v]]) swap(u , v);
		res = (res + query(1 , dfn[top[u]] , dfn[u]))%MOD;
		u = fa[top[u]];
	}
	if(dep[u] < dep[v]) swap(u , v);
	res = (res + query(1 , dfn[v] , dfn[u]))%MOD;
	return res;
}


void solve(){
	cin >> n >> m >> r >> MOD;
	for(int i = 1; i <= n ; i ++) cin >> a[i];
	for(int i = 1 ; i < n ; i ++){
		int u , v;	cin >> u >> v;
		g[u].push_back(v) , g[v].push_back(u);
	}
	dfs1(r,0),dfs2(r,r);
	build(1 , 1 , n);
	while(m --){
		int op;	cin>>op;
		int u , v , x;
		if(op == 1){
			cin >> u >> v >> x;
			add2(u , v , x);
		}else if(op == 2){
			cin >> u >> v;
			cout << query2(u , v) <<'\n';
		}else if(op == 3){
			cin >> u >> x;
			add1(u , x);
		}else{
			cin >> x;
			cout << query1(x) << '\n';
		}
	}
	
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	solve();
	return 0;
}
```

