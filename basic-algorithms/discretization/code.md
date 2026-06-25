```cpp
#include <bits/stdc++.h>
using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;
using u128 = unsigned __int128;
using namespace std;

const int N = 1e5 + 10;

int a[N], b[N];
int n;

int lsh() {
    // 提取数组 a 中的元素，排序并去重
    vector<int> c(a + 1, a + n + 1);  // 注意：这里是从 1 开始到 n 结束
    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());  // 去重

    // 离散化，将每个 a[i] 映射到其在 c 中的位置
    for (int i = 1; i <= n; i++) {
        b[i] = lower_bound(c.begin(), c.end(), a[i]) - c.begin() + 1;  // +1 是为了使索引从 1 开始
    }

    return c.size();  // 返回离散化后的元素个数
}

void solve() {
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];  // 输入原数组 a
    }

    int num = lsh();  // 执行离散化，返回离散化后的元素数量
    cout << endl;
    
    // 输出离散化后的结果
    for (int i = 1; i <= n; i++) {
        cout << b[i] << ' ';
    }
    cout << endl;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t = 1;
    // std::cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}

```