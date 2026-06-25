```cpp
int lowbit(int x) 
{
    return x * -x;
}

void add(int x)
{
    while(x <= n) t[x] ++, x += lowbit(x);
}

int get(int x)
{
    int ans = 0;
    while(x) ans += t[x] , x -= lowbit(x);
    return ans;
}

//离线处理询问
for(int i = 1 ; i <= m ; i ++)
{
	int l , r, x;	cin >> l >> r >> x;
    v[l - 1].push_back({x , i , -1});
    v[r].push_back({x , i , 1});
}

for(int i = 1; i <= n ; i ++)
{
	add(a[i]);
	for(auto[x , id , tp] : v[i])
    {
        ans[i] += get(x) * tp;
    }
}


```

