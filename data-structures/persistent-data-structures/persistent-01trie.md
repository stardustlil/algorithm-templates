# 区间最大异或

```cpp
    #include <bits/stdc++.h>
    using namespace std;
    const int N = 6e5+10;
    
    int ch[N * 25][2] , idx , root[N] , siz[N * 25];
    int cnt;
    void insert(int x)
    {
    	root[++cnt] = ++idx;
        int r1 = root[cnt - 1];
        int r2 = root[cnt];
    	for(int i = 23 ; i >= 0 ; i --)
        {
    		int j = x >> i & 1;
            ch[r2][!j] = ch[r1][!j];
            ch[r2][j] = ++idx;
            r1 = ch[r1][j] , r2 = ch[r2][j];
            siz[r2] = siz[r1] + 1;
        }
    }
    
    
    int query(int x , int y , int v)
    {
    	int res = 0;
        for(int i = 23 ; i >= 0 ; i --)
        {
    		int j = v >> i & 1;
            if(siz[ch[y][!j]] > siz[ch[x][!j]])
            {
                res += 1 << i;
                x = ch[x][!j];
                y = ch[y][!j];
            }else
            {
                x = ch[x][j];
                y = ch[y][j];
            }
        }
     	return res;
    }
    
    int n , m;
    void solve()
    {
        cin >> n >> m;
        insert(0);
        int s = 0;
        for(int i = 1; i <= n ; i ++)
        {
            int x;	cin >> x;
            s ^= x;
            insert(s);
        }
        while(m --)
        {
    		char op;	cin >> op;
            if(op == 'A')
            {
    			int x;	cin >> x;
    			s ^= x;
                insert(s);
            }else
            {	
    			int l , r , v;	cin >> l >> r >>v;
            	cout << query(root[l - 1] , root[r] , s ^ v) << '\n';
            }
        }
    }
    int main()
    {
        ios::sync_with_stdio(false);
        cin.tie(0);
        solve();
        return 0;
    }
    
    
```



