## 字符串哈希

### 常规哈希

```cpp
const int MOD = 1e9+7 , P = 31;

//获取一个字符串的哈希值
ll get_hash(string &s)
{
    ll pp = 1, v = 0;
    for(auto c : s)
    {
        v = (v + (c - 'a' + 1)* pp)%MOD;
        pp = pp * p % MOD;
    }
    return v;
}

```

### 前缀哈希

```cpp
const int MOD = 1e9 + 7 , P = 31;


vector<ll> v;
vector<ll> pp;
void init_hash(string &s)
{
	int n = s.size();
    v.resize(n + 1, 0);
    pp.resize(n + 1, 1);
    
    for(int i = 1 ; i <= n ; i ++)
    {
        v[i] = (v[i - 1] * P + s[i - 1] - 'a' + 1)%MOD;
        pp[i] = (pp[i - 1] * P)%MOD;
    }
}

ll get_hash(int l , int r)
{
    return (v[r + 1] - v[l] * pp[r - l + 1]%MOD + MOD)%MOD;
}

```

