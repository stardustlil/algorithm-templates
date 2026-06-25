>在 "100 game" 这个游戏中，两名玩家轮流选择从 `1` 到 `10` 的任意整数，累计整数和，先使得累计整数和 **达到或超过** 100 的玩家，即为胜者。
>
>如果我们将游戏规则改为 “玩家 **不能** 重复使用整数” 呢？
>
>例如，两个玩家可以轮流从公共整数池中抽取从 1 到 15 的整数（不放回），直到累计整数和 >= 100。
>
>给定两个整数 `maxChoosableInteger` （整数池中可选择的最大数）和 `desiredTotal`（累计和），若先出手的玩家能稳赢则返回 `true` ，否则返回 `false` 。假设两位玩家游戏时都表现 **最佳** 。
>
> 
>
>**示例 1：**
>
>```
>输入：maxChoosableInteger = 10, desiredTotal = 11
>输出：false
>解释：
>无论第一个玩家选择哪个整数，他都会失败。
>第一个玩家可以选择从 1 到 10 的整数。
>如果第一个玩家选择 1，那么第二个玩家只能选择从 2 到 10 的整数。
>第二个玩家可以通过选择整数 10（那么累积和为 11 >= desiredTotal），从而取得胜利.
>同样地，第一个玩家选择任意其他整数，第二个玩家都会赢。
>```
>
>**示例 2:**
>
>```
>输入：maxChoosableInteger = 10, desiredTotal = 0
>输出：true
>```
>
>**示例 3:**
>
>```
>输入：maxChoosableInteger = 10, desiredTotal = 1
>输出：true
>```
>
> 
>
>**提示:**
>
>- `1 <= maxChoosableInteger <= 20`
>- `0 <= desiredTotal <= 300`

```cpp
class Solution {
public:
    int mem[1 << 21]; // 记忆化数组

    bool dfs(int status, int m, int n, int sum) {
        // 如果当前状态已经计算过，直接返回缓存值
        if (mem[status] != -1) return mem[status];

        // 遍历每个数字
        for (int i = 1; i <= n; i++) {
            // 检查数字 i 是否可以选择（对应的位为 1）
            if ((status & (1 << i)) == 0) continue;

            // 如果选择 i 后总和达到或超过目标，当前玩家获胜
            if (sum + i >= m) return mem[status] = true;

            // 尝试选择 i，并递归判断对手是否会输
            if (!dfs(status ^ (1 << i), m, n, sum + i)) {
                return mem[status] = true;
            }
        }

        // 如果所有选择都不能获胜，返回 false
        return mem[status] = false;
    }

    bool canIWin(int n, int m) {
        memset(mem, -1, sizeof(mem)); // 初始化记忆化数组

        // 特殊情况：目标为 0 时，当前玩家直接获胜
        if (m == 0) return true;

        // 如果所有数字的总和小于目标值，直接返回 false
        if (n * (n + 1) / 2 < m) return false;

        // 初始化状态：所有数字均可选择
        int status = (1 << (n + 1)) - 1;

        // 从状态 status 开始搜索
        return dfs(status, m, n, 0);
    }
};
```

