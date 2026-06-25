```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 2e5+10;

int n , k;

struct E{
	int x , y , z , cnt , s;
	bool operator == (E &v){
		return x == v.x && y == v.y && z == v.z;
	}
}a[N];

inline int lowbit(int x){return x & -x;}

int s[N];

void add(int x , int v){
	while(x <= k){
		s[x] += v;
		x += lowbit(x);
	}
}

int sum(int x){
	int res = 0;
	while(x){
		res += s[x];
		x -= lowbit(x);
	}
	return res;
}


void CDQ(int l , int r){
	if(l == r) return;
	int mid = l + r >> 1;
	CDQ(l , mid) , CDQ(mid+1,r);
	int i = l , j = mid+1;
	//统计左区间对右区间的贡献
    while(i <= mid && j <= r){
		if(a[i].y <= a[j].y) add(a[i].z , a[i].cnt) ,i++; 
		else a[j].s += sum(a[j].z) , j ++;
	}
	while(i <= mid) add(a[i].z , a[i].cnt) , i ++;
	while(j <= r) a[j].s += sum(a[j].z) , j++;
	//清空树状数组
	for(int i = l ; i <= mid ; i ++) add(a[i].z , -a[i].cnt);
	//对y排序
	sort(a+l,a+r+1,[&](E&A,E&B){
		return A.y < B.y;
	});
}
int ans[N];
void solve(){
	cin >> n >> k;
	for(int i = 1; i <= n ; i ++){
		cin >> a[i].x >> a[i].y >> a[i].z;
		a[i].cnt = 1;
	}
	//按x排序(注意对x排序的时候要保证	x相同的时候y,z也要从小到大)
    //CDQ 要求在合并阶段左区点的 y 递增
	sort(a+1,a+1+n,[&](E&a,E&b){
		if(a.x != b.x) return a.x < b.x;
		if(a.y != b.y) return a.y < b.y;
		return a.z < b.z;
	});
	
	//去重
	int idx = 1;
	for(int i = 2 ; i <= n ; i ++){
		if(a[i] == a[idx]) a[idx].cnt ++;
		else a[++idx] = a[i];
	}

	CDQ(1,idx);
	//统计答案
	for(int i = 1; i <= idx ; i ++){
		ans[a[i].s + a[i].cnt - 1] += a[i].cnt;
	}
	for(int i = 0 ; i < n ; i ++) cout << ans[i] << '\n';
	
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	solve();
	return 0;
}
```

