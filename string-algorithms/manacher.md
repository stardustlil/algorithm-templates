## 寻找最长回文子串

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;


void solve() {
    string t;   cin >> t;
    string s = "^";
    for(char c : t)
    {
        s += '#';
        s += c;
    }    
    s += "#$";

    int n = s.size();
    vector<int>d(n - 2 , 0);
    d[1] = 1;
    int mid = 0 , r = 0;
    int mx = 0;
    for(int i = 2; i < d.size(); i ++)
    {
        int len = 1;
        if(i < r)
        {
            len = min(d[mid * 2 - i] , r - i);
        }
        while(s[i - len] == s[i + len])
        {
            len ++;
            mid = i , r = i + len;
        }
        d[i] = len;
        mx = max(mx , d[i] - 1);
    }
    cout << mx;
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

## 2.寻找最长后缀回文串

```cpp
#include <bits/stdc++.h>
#define endl '\n'
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using i128 = __int128;
using namespace std;

void solve() {
    string t;   cin >> t;
    string s = "^";
    for(char c : t)
    {
        s +='#';
        s += c;
    }
    s +="#$";
    int n = s.size();
    vector<int>d(n + 1 , 0);
    d[1] = 1;
    int l = 0 , r = 0;
    for(int i = 2 ; i < n - 1; i ++)
    {
        if(i <= r)
        {
            d[i] = min(d[l + r - i] , r - i + 1);
        }
        while(s[i - d[i]] == s[i + d[i]])
        {
            d[i] ++;
        }
        if(i + d[i] - 1 > r)
        {
            l = i - d[i] + 1; 
            r = i + d[i] - 1;
        }
    }


    int n2 = t.size();
    //判断i到n2是否是回文串
    int pos = -1;
    for(int i = 0; i < n2 ; i ++)
    {
        //如果长度为奇数
        if((n2 - i) & 1)
        {
            int mid = (n2 + i - 1) >> 1;
            int j = (mid + 1) << 1;
            if(d[j] - 1 >= n2 - i)
            {
                pos = i;
                break;
            }
        }else //长度为偶数
        {
            int mid = (n2 + i - 1) >> 1;
            int j = (mid + 1) << 1;
            if(d[j + 1] >= n2 - i)
            {
                pos = i;
                break;
            }
        }
    }
    for(int i = 0 ; i < n2 ; i ++) cout << t[i];
    for(int i = pos - 1 ; i >= 0 ; i --)
    {
        cout << t[i];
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

