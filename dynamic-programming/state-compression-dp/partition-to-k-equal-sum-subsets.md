>给定一个整数数组 `nums` 和一个正整数 `k`，找出是否有可能把这个数组分成 `k` 个非空子集，其总和都相等。
>
> 
>
>**示例 1：**
>
>```
>输入： nums = [4, 3, 2, 3, 5, 2, 1], k = 4
>输出： True
>说明： 有可能将其分成 4 个子集（5），（1,4），（2,3），（2,3）等于总和。
>```
>
>**示例 2:**
>
>```
>输入: nums = [1,2,3,4], k = 3
>输出: false
>```
>
> 
>
>**提示：**
>
>- `1 <= k <= len(nums) <= 16`
>- `0 < nums[i] < 10000`
>- 每个元素的频率在 `[1,4]` 范围内

```cpp
    #include <bits/stdc++.h>

    using namespace std;
    class Solution {
public:
    int mem[(1 << 16) + 5];
    bool dfs(int status , int len , int k ,int sum,vector<int> &nums)
    {
        if(mem[status] != -1) return mem[status];
        if(k == 0) return status == 0;
        bool ans = false;
        for(int i = 0 ; i < nums.size() ; i ++)
        {
            if((status & (1 << i)) != 0 && nums[i] + sum <= len)
            {
                if(nums[i] + sum == len) 
                {
                   ans =  dfs(status ^(1 << i) , len , k - 1, 0 ,nums);
                }else
                {
                   ans = dfs(status ^(1 << i) , len , k , sum + nums[i] , nums);
                }
                if(ans) break;
            }
        }
        mem[status] = ans;
        return ans;
    }
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        //特殊情况(如果累加和不能被4整除， 一定不能划分成k个相等的的子集)
        memset(mem , -1 , sizeof(mem));
        int sum = 0;
        for(auto &i : nums) sum += i;
        if(sum % k != 0) return false;
        int n = nums.size();
        int len = sum/k;
        int status = (1 << n) - 1;
        return dfs(status , len , k , 0 , nums);
    }
};
```

