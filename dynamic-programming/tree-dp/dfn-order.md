## 1.移除子树后的二叉树高度

>给你一棵 **二叉树** 的根节点 `root` ，树中有 `n` 个节点。每个节点都可以被分配一个从 `1` 到 `n` 且互不相同的值。另给你一个长度为 `m` 的数组 `queries` 。
>
>你必须在树上执行 `m` 个 **独立** 的查询，其中第 `i` 个查询你需要执行以下操作：
>
>- 从树中 **移除** 以 `queries[i]` 的值作为根节点的子树。题目所用测试用例保证 `queries[i]` **不** 等于根节点的值。
>
>返回一个长度为 `m` 的数组 `answer` ，其中 `answer[i]` 是执行第 `i` 个查询后树的高度。
>
>**注意：**
>
>- 查询之间是独立的，所以在每个查询执行后，树会回到其 **初始** 状态。
>- 树的高度是从根到树中某个节点的 **最长简单路径中的边数** 。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode.com/uploads/2022/09/07/binaryytreeedrawio-1.png)
>
>```
>输入：root = [1,3,4,2,null,6,5,null,null,null,null,null,7], queries = [4]
>输出：[2]
>解释：上图展示了从树中移除以 4 为根节点的子树。
>树的高度是 2（路径为 1 -> 3 -> 2）。
>```
>
>**示例 2：**
>
>![img](https://assets.leetcode.com/uploads/2022/09/07/binaryytreeedrawio-2.png)
>
>```
>输入：root = [5,8,9,2,1,3,7,4,6], queries = [3,2,4,8]
>输出：[3,2,3,2]
>解释：执行下述查询：
>- 移除以 3 为根节点的子树。树的高度变为 3（路径为 5 -> 8 -> 2 -> 4）。
>- 移除以 2 为根节点的子树。树的高度变为 2（路径为 5 -> 8 -> 1）。
>- 移除以 4 为根节点的子树。树的高度变为 3（路径为 5 -> 8 -> 2 -> 6）。
>- 移除以 8 为根节点的子树。树的高度变为 2（路径为 5 -> 9 -> 3）。
>```
>
> 
>
>**提示：**
>
>- 树中节点的数目是 `n`
>- `2 <= n <= 105`
>- `1 <= Node.val <= n`
>- 树中的所有值 **互不相同**
>- `m == queries.length`
>- `1 <= m <= min(n, 104)`
>- `1 <= queries[i] <= n`
>- `queries[i] != root.val`
>
>

```cpp
#include <bits/stdc++.h>
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;
using namespace std;
const int N = 1e5+10;
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
// struct TreeNode {
//     int val;
//     TreeNode *left;
//     TreeNode *right;
//     TreeNode() : val(0), left(nullptr), right(nullptr) {}
//     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
//     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
// };


int maxl[N] , maxr[N];  //维护从0到i的最大值，从i到 n+ 1的最大值。
int siz[N] , deep[N];
int dfn[N];
int dfnCnt = 0;
void dfs(TreeNode *x , int k)
{
    int i = ++dfnCnt;
    dfn[x->val] = i;
    deep[i] = k;
    siz[i] = 1;
    if(x->left != nullptr)
    {
        dfs(x -> left , k + 1);
        siz[i] += siz[dfn[x -> left -> val]];
    }
    if(x -> right != nullptr)
    {
        dfs(x ->right , k + 1);
        siz[i] += siz[dfn[x -> right -> val]];
    }
}
void reset()
{
    memset(maxl , 0 , sizeof(maxl));
    memset(maxr , 0 , sizeof(maxr));
    memset(siz , 0 , sizeof(siz));
    memset(deep , 0 , sizeof(deep));
    memset(dfn , 0 , sizeof(dfn));
    dfnCnt = 0;
}

vector<int> solve(TreeNode* root, vector<int>& queries)
{
    reset();
    dfs(root , 0);
    for(int i = 1 ; i <= dfnCnt ; i++)
    {
        maxl[i] = max(maxl[i - 1] , deep[i]);
    }
    maxr[dfnCnt + 1] = 0;
    for(int i = dfnCnt ; i >= 1 ; i --)
    {
        maxr[i] = max(maxr[i+1] , deep[i]);
    }
    vector<int> ans;
    for(auto &i : queries)
    {
        int leftmax = maxl[dfn[i] - 1];
        int rightmax = maxr[dfn[i] + siz[dfn[i]]];
        ans.push_back(max(leftmax , rightmax));
    }
    return ans;
}
class Solution {
public:
    vector<int> treeQueries(TreeNode* root, vector<int>& queries) {
        return solve(root , queries);
    }
};

```

## 2.选课

>
>
># [CTSC1997] 选课
>
>## 题目描述
>
>在大学里每个学生，为了达到一定的学分，必须从很多课程里选择一些课程来学习，在课程里有些课程必须在某些课程之前学习，如高等数学总是在其它课程之前学习。现在有 $N$ 门功课，每门课有个学分，每门课有一门或没有直接先修课（若课程 a 是课程 b 的先修课即只有学完了课程 a，才能学习课程 b）。一个学生要从这些课程里选择 $M$ 门课程学习，问他能获得的最大学分是多少？
>
>## 输入格式
>
>第一行有两个整数 $N$ , $M$ 用空格隔开。( $1 \leq N \leq 300$ , $1 \leq M \leq 300$ )
>
>接下来的 $N$ 行,第 $I+1$ 行包含两个整数 $k_i $和 $s_i$, $k_i$ 表示第I门课的直接先修课，$s_i$ 表示第I门课的学分。若 $k_i=0$ 表示没有直接先修课（$1 \leq {k_i} \leq N$ , $1 \leq {s_i} \leq 20$）。
>
>## 输出格式
>
>只有一行，选 $M$ 门课程的最大得分。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>7  4
>2  2
>0  1
>0  4
>2  1
>7  1
>7  6
>2  2
>```
>
>### 样例输出 #1
>
>```
>13
>```

### 解法1（朴素解法）

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;
const int N = 310 , M = 310;

int n , m;

vector<int> g[N];
int v[N];


//dfs(i , j , k) 表示第i个节点，考虑前j个子树，选k门课的最大价值。
int mem[N][N][M];
int dfs(int i , int j  , int k)
{
    if(mem[i][j][k] != -1) return mem[i][j][k];
    if(k == 0) return 0;
    if(j == 0 || k == 1) return v[i];

    //不选最后一门课
    int ans = dfs(i , j - 1 , k);
    //第j个子树的头节点
    int u = g[i][j - 1];
    //选最后一门课
    for(int s = 1 ; s < k ; s ++)
    {
        ans = max(ans , dfs(i , j - 1, k - s) + dfs(u , g[u].size() , s));
    }
    mem[i][j][k] = ans;
    return ans;
}


void solve()
{
    cin >> n >> m;
    for(int i = 1 ; i <= n ; i++)
    {
        int t; cin >> t;
        g[t].push_back(i);
        cin >> v[i];
    }
    memset(mem , -1 , sizeof(mem));
    int ans = dfs(0 , g[0].size() , m + 1);
    cout << ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    solve();
    return 0;
}

```

