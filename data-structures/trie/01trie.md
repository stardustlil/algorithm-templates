# 最大异或对

```cpp
#include <bits/stdc++.h>
using namespace std;
const int N = 1e5+10;

int ch[N * 32][2] , idx;

void insert(int x)
{
	int p = 0;
    for(int i = 30 ; i >= 0 ; i --)
    {
        int j = x >> i & 1;
        if(!ch[p][j]) ch[p][j] = ++idx;
        p = ch[p][j];
    }
}

int query(int x)
{
	int p = 0 , res = 0;
    for(int i = 30 ; i >= 0 ; i --)
    {
		int j = x >> i & 1;
        if(ch[p][!j]) 
        {
			res += 1 << i;
            p = ch[p][!j];
        }else p = ch[p][j];
    }
	return res;
}
int n, a[N];
void solve()
{
	cin >> n;
    for(int i = 1; i <= n ; i ++)
    {
		cin >>a[i];
        insert(a[i]);
    }
    int ans = 0;
    for(int i = 1 ; i <= n ; i++)
    {
		ans = max(ans , query(a[i]));
    }
	cout << ans << '\n';
}


int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
    solve();
	return 0;
}



```

