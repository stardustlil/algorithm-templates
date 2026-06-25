# 区间哈希递推

## 1.后缀哈希

>$$
>suf[i] = \sum_{j = i}^{n}{p ^{j - i} \times s[j]} \\suf[i - 1] = \sum_{j=i-1}^{n}{p^{j - i +1}\times{s[j]}} \\ \Rightarrow suf[i -1 =  {s[i - 1]} + {\sum_{j = i}^{n}{p^{j - i}}\times{s[j]} \times p} \\ \Rightarrow suf[i - 1] =  s[i - 1] + {suf[i]\times p}
>$$
>
>

## 2.前缀哈希

>$$
>pre[i]=\sum_{j = 1}^{i}{p ^{j - 1} \times {s[j]}} \\
>pre[i + 1] = \sum_{j = 1}^{i + 1}p^{j - 1} \times s[j] \\
>pre[i + 1] = s[i + 1] * p^i + pre[i - 1]
>\\ pre[i] = pre[i - 1] + s[i]\times p ^{i - 1}
>$$





```cpp
    #include <bits/stdc++.h>
    #define endl '\n'
    using i64 = long long;
    using u64 = unsigned long long;
    using u32 = unsigned;
    using u128 = unsigned __int128;
    using i128 = __int128;
    using namespace std;
    const int  N = 5e5+10 , MOD = 1e9+7;

    int pre[N] , suf[N];
    char s[N];
    void solve() {
        scanf("%s" , s + 1);
        int n = strlen(s + 1);
        
        for(int i = n ; i >= 1 ; i --)
        {
            suf[i] = (suf[i + 1] * 26LL + s[i] - 'A')%MOD; 
        }
        reverse(s + 1 , s + n + 1);
        int base = 1;
        for(int i = 1; i <= n ; i ++)
        {
            pre[i] = (1LL * pre[i - 1] + 1LL * (s[i] - 'A') * base)% MOD;
            base = (base * 26LL)% MOD;
        }
        reverse(s + 1, s + n + 1);
        reverse(pre + 1, pre + n + 1);
        for(int i = 1; i <= n ; i ++)
        {
            if(pre[i] == suf[i])
            {
                for(int j = 1; j <= n ; j ++)
                {
                    cout << s[j];
                }
                for(int j = i - 1; j >= 1; j --)
                {
                    cout << s[j];
                }
                return;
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

