## 1.二叉搜索子树的最大键值和

>给你一棵以 `root` 为根的 **二叉树** ，请你返回 **任意** 二叉搜索子树的最大键值和。
>
>二叉搜索树的定义如下：
>
>- 任意节点的左子树中的键值都 **小于** 此节点的键值。
>- 任意节点的右子树中的键值都 **大于** 此节点的键值。
>- 任意节点的左子树和右子树都是二叉搜索树。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/03/07/sample_1_1709.png)
>
>```
>输入：root = [1,4,3,2,4,2,5,null,null,null,null,null,null,4,6]
>输出：20
>解释：键值为 3 的子树是和最大的二叉搜索树。
>```
>
>**示例 2：**
>
>![img](https://assets.leetcode-cn.com/aliyun-lc-upload/uploads/2020/03/07/sample_2_1709.png)
>
>```
>输入：root = [4,3,null,1,2]
>输出：2
>解释：键值为 2 的单节点子树是和最大的二叉搜索树。
>```
>
>**示例 3：**
>
>```
>输入：root = [-4,-2,-5]
>输出：0
>解释：所有节点键值都为负数，和最大的二叉搜索树为空。
>```
>
>**示例 4：**
>
>```
>输入：root = [2,1,3]
>输出：6
>```
>
>**示例 5：**
>
>```
>输入：root = [5,4,8,3,null,6,3]
>输出：7
>```
>
> 
>
>**提示：**
>
>- 每棵树有 `1` 到 `40000` 个节点。
>- 每个节点的键值在 `[-4 * 10^4 , 4 * 10^4]` 之间。

```cpp
#include <bits/stdc++.h>
using namespace std;
/**
struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};
**/

/**
 * 信息集定义：
 * {
 *  bool isBST;
 *  int sum;
 *  int min;
 *  int max; 
 * }
 * **/

struct info{
    bool isBST;
    int sum;
    int maxv;
    int minv;
    int maxsum;
};

info dfs(TreeNode * root)
{
    if(root == nullptr)
    {
        return {true , 0 , INT_MIN , INT_MAX , 0};
    }
    info il = dfs(root->left);
    info ir = dfs(root->right);
    int sum = il.sum + ir.sum + root->val;
    int maxv = max(root->val , max(il.maxv , ir.maxv));
    int minv = min(root->val , min(il.minv , ir.minv));
    bool isBST = il.isBST && ir.isBST && il.maxv < root->val && ir.minv > root->val;
    int maxsum = max(il.maxsum , ir.maxsum);
    if(isBST)
    {
        maxsum = max(sum , maxsum);
    }
    return {isBST, sum , maxv , minv, maxsum};
}

    
class Solution {
public:
    int maxSumBST(TreeNode* root) {
        return dfs(root).maxsum;    
    }
};
```

## 2.二叉树的最大直径

>给你一棵二叉树的根节点，返回该树的 **直径** 。
>
>二叉树的 **直径** 是指树中任意两个节点之间最长路径的 **长度** 。这条路径可能经过也可能不经过根节点 `root` 。
>
>两节点之间路径的 **长度** 由它们之间边数表示。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode.com/uploads/2021/03/06/diamtree.jpg)
>
>```
>输入：root = [1,2,3,4,5]
>输出：3
>解释：3 ，取路径 [4,2,1,3] 或 [5,2,1,3] 的长度。
>```
>
>**示例 2：**
>
>```
>输入：root = [1,2]
>输出：1
>```
>
> 
>
>**提示：**
>
>- 树中节点数目在范围 `[1, 104]` 内
>- `-100 <= Node.val <= 100`

```cpp
#include <bits/stdc++.h>
using namespace std;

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


struct info{
    int d , height;//直径
};


info dfs(TreeNode *x)
{
    if(x == nullptr) return {0 , 0};
    info il = dfs(x -> left);
    info ir = dfs(x -> right);
    int height = max(ir.height , il.height) + 1;
    int d = max(il.d , ir.d);
    d = max(d , il.height + ir.height); 
    return {d , height};
}


class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        return dfs(root).d;
    }
};
```

## 3.二叉树中分配硬币

>给你一个有 `n` 个结点的二叉树的根结点 `root` ，其中树中每个结点 `node` 都对应有 `node.val` 枚硬币。整棵树上一共有 `n` 枚硬币。
>
>在一次移动中，我们可以选择两个相邻的结点，然后将一枚硬币从其中一个结点移动到另一个结点。移动可以是从父结点到子结点，或者从子结点移动到父结点。
>
>返回使每个结点上 **只有** 一枚硬币所需的 **最少** 移动次数。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode.com/uploads/2019/01/18/tree1.png)
>
>```
>输入：root = [3,0,0]
>输出：2
>解释：一枚硬币从根结点移动到左子结点，一枚硬币从根结点移动到右子结点。
>```
>
>**示例 2：**
>
>![img](https://assets.leetcode.com/uploads/2019/01/18/tree2.png)
>
>```
>输入：root = [0,3,0]
>输出：3
>解释：将两枚硬币从根结点的左子结点移动到根结点（两次移动）。然后，将一枚硬币从根结点移动到右子结点。
>```
>
> 
>
>**提示：**
>
>- 树中节点的数目为 `n`
>- `1 <= n <= 100`
>- `0 <= Node.val <= n`
>- 所有 `Node.val` 的值之和是 `n`

```cpp
#include <bits/stdc++.h>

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


struct info{
    int steps, coins , nums;
};

info dfs(TreeNode * x)
{
    if(x == nullptr) return {0 , 0 , 0}; 
    info il = dfs(x->left);
    info ir = dfs(x ->right);
    int nums = il.nums + ir.nums + 1;
    int coins = il.coins + ir.coins + x->val;
    int steps = il.steps + ir.steps + abs(il.coins - il.nums) + abs(ir.coins - ir.nums);
    return {steps , coins , nums};
}


class Solution {
public:
    int distributeCoins(TreeNode* root) {
        return dfs(root).steps;
    }
};

```

## 4.没有上司的舞会

># 没有上司的舞会
>
>## 题目描述
>
>某大学有 $n$ 个职员，编号为 $1\ldots n$。
>
>他们之间有从属关系，也就是说他们的关系就像一棵以校长为根的树，父结点就是子结点的直接上司。
>
>现在有个周年庆宴会，宴会每邀请来一个职员都会增加一定的快乐指数 $r_i$，但是呢，如果某个职员的直接上司来参加舞会了，那么这个职员就无论如何也不肯来参加舞会了。
>
>所以，请你编程计算，邀请哪些职员可以使快乐指数最大，求最大的快乐指数。
>
>## 输入格式
>
>输入的第一行是一个整数 $n$。
>
>第 $2$ 到第 $(n + 1)$ 行，每行一个整数，第 $(i+1)$ 行的整数表示 $i$ 号职员的快乐指数 $r_i$。
>
>第 $(n + 2)$ 到第 $2n$ 行，每行输入一对整数 $l, k$，代表 $k$ 是 $l$ 的直接上司。
>
>## 输出格式
>
>输出一行一个整数代表最大的快乐指数。
>
>## 样例 #1
>
>### 样例输入 #1
>
>```
>7
>1
>1
>1
>1
>1
>1
>1
>1 3
>2 3
>6 4
>7 4
>4 5
>3 5
>```
>
>### 样例输出 #1
>
>```
>5
>```
>
>## 提示
>
>#### 数据规模与约定
>
>对于 $100\%$ 的数据，保证 $1\leq n \leq 6 \times 10^3$，$-128 \leq r_i\leq 127$，$1 \leq l, k \leq n$，且给出的关系一定是一棵树。
>
>

```cpp
#include <bits/stdc++.h>
using namespace std;

const int N = 6e3+10;

struct edge{
    int to;
};


vector <edge> g[N];
int n;
int happy[N];
bool isRoot[N];
int dp[N][2];

void dfs(int u)
{
    dp[u][1] = happy[u];
    for(int i = 0 ; i < g[u].size() ; i++)
    {
        int child = g[u][i].to;
        dfs(child);
        dp[u][0] += max(dp[child][0] , dp[child][1]);
        dp[u][1] += dp[child][0];
    }
}

void solve()
{
    cin >> n;
    for(int i = 1 ; i <= n; i++) cin >> happy[i];
    memset(isRoot , true , sizeof(isRoot));
    for(int i = 0 ; i < n-1; i ++)
    {
        int k , l; cin >> l >> k;
        g[k].push_back({l});
        isRoot[l] = false;
    }
    for(int i = 1 ; i <= n ; i++)
    {
        if(isRoot[i])
        {
            dfs(i);
            cout << max(dp[i][0] , dp[i][1]);
            break;
        }
    }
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

## 5.路径总和

>给定一个二叉树的根节点 `root` ，和一个整数 `targetSum` ，求该二叉树里节点值之和等于 `targetSum` 的 **路径** 的数目。
>
>**路径** 不需要从根节点开始，也不需要在叶子节点结束，但是路径方向必须是向下的（只能从父节点到子节点）。
>
> 
>
>**示例 1：**
>
>![img](https://assets.leetcode.com/uploads/2021/04/09/pathsum3-1-tree.jpg)
>
>```
>输入：root = [10,5,-3,3,2,null,11,3,-2,null,1], targetSum = 8
>输出：3
>解释：和等于 8 的路径有 3 条，如图所示。
>```
>
>**示例 2：**
>
>```
>输入：root = [5,4,8,11,null,13,4,7,2,null,null,5,1], targetSum = 22
>输出：3
>```
>
> 
>
>**提示:**
>
>- 二叉树的节点个数的范围是 `[0,1000]`
>- `-109 <= Node.val <= 109` 
>- `-1000 <= targetSum <= 1000` 
>
> 
>
>

```cpp
#include <bits/stdc++.h>
using namespace std;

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

//重点是维护前缀和信息

int ans = 0;
// sum: 从头节点到x的父节点的累加和
void f(TreeNode * x , int target , long long sum, unordered_map<long long , int>& presum)
{
    if(x == nullptr) return;
    sum += x->val;  
    if (presum.find(sum - target) != presum.end()) {
        ans += presum[sum - target];
    }
    presum[sum] ++;
    f(x->left , target , sum , presum);
    f(x->right ,target,  sum , presum);
    presum[sum] --;
}


int solve(TreeNode * root , int sum)
{
    unordered_map<long long , int>presum;
    presum[0] ++;
    ans = 0;
    f(root , sum , 0 , presum);
    return ans;
}
class Solution {
public:
    int pathSum(TreeNode* root, int targetSum) {
        return solve(root , targetSum);
    }
};

```

