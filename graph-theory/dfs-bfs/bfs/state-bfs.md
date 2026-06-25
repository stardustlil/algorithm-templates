## 1.贴纸拼词

>
>
>我们有 `n` 种不同的贴纸。每个贴纸上都有一个小写的英文单词。
>
>您想要拼写出给定的字符串 `target` ，方法是从收集的贴纸中切割单个字母并重新排列它们。如果你愿意，你可以多次使用每个贴纸，每个贴纸的数量是无限的。
>
>返回你需要拼出 `target` 的最小贴纸数量。如果任务不可能，则返回 `-1` 。
>
>**注意：**在所有的测试用例中，所有的单词都是从 `1000` 个最常见的美国英语单词中随机选择的，并且 `target` 被选择为两个随机单词的连接。
>
> 
>
>**示例 1：**
>
>```
>输入： stickers = ["with","example","science"], target = "thehat"
>输出：3
>解释：
>我们可以使用 2 个 "with" 贴纸，和 1 个 "example" 贴纸。
>把贴纸上的字母剪下来并重新排列后，就可以形成目标 “thehat“ 了。
>此外，这是形成目标字符串所需的最小贴纸数量。
>```
>
>**示例 2:**
>
>```
>输入：stickers = ["notice","possible"], target = "basicbasic"
>输出：-1
>解释：我们不能通过剪切给定贴纸的字母来形成目标“basicbasic”。
>```
>
> 
>
>**提示:**
>
>- `n == stickers.length`
>- `1 <= n <= 50`
>- `1 <= stickers[i].length <= 10`
>- `1 <= target.length <= 15`
>- `stickers[i]` 和 `target` 由小写英文单词组成

```cpp
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minStickers(vector<string>& stickers, string target) {
        int n = target.size();
        // 统计每张贴纸的字符频率
        vector<vector<int>> stickerCounts;
        for (auto& sticker : stickers) {
            vector<int> count(26, 0);
            for (char c : sticker) {
                count[c - 'a']++;
            }
            stickerCounts.push_back(count);
        }

        // BFS 队列，保存当前目标字符串状态和所需贴纸数量
        queue<pair<string, int>> q;
        q.push({target, 0});
        unordered_set<string> visited;  // 记录已访问状态
        visited.insert(target);

        while (!q.empty()) {
            auto [curTarget, steps] = q.front();
            q.pop();

            // 如果目标字符串已经为空，返回所需贴纸数
            if (curTarget.empty()) {
                return steps;
            }

            // 当前目标字符串的字符频率统计
            vector<int> targetCount(26, 0);
            for (char c : curTarget) {
                targetCount[c - 'a']++;
            }

            // 遍历每张贴纸
            for (auto& sticker : stickerCounts) {
                // 如果当前贴纸对目标字符串没有贡献，跳过
                if (sticker[curTarget[0] - 'a'] == 0) continue;

                // 使用贴纸覆盖目标字符串，生成新状态
                string nextTarget;
                for (int i = 0; i < 26; i++) {
                    if (targetCount[i] > 0) {
                        int remaining = targetCount[i] - sticker[i];
                        nextTarget += string(max(0, remaining), 'a' + i);
                    }
                }

                // 如果新状态未访问过，加入队列
                if (!visited.count(nextTarget)) {
                    q.push({nextTarget, steps + 1});
                    visited.insert(nextTarget);
                }
            }
        }

        // 无法拼接目标字符串
        return -1;
    }
};
```

## 2.单词接龙1

>在字典（单词列表） `wordList` 中，从单词 `beginWord` 和 `endWord` 的 **转换序列** 是一个按下述规格形成的序列：
>
>- 序列中第一个单词是 `beginWord` 。
>- 序列中最后一个单词是 `endWord` 。
>- 每次转换只能改变一个字母。
>- 转换过程中的中间单词必须是字典 `wordList` 中的单词。
>
>给定两个长度相同但内容不同的单词 `beginWord` 和 `endWord` 和一个字典 `wordList` ，找到从 `beginWord` 到 `endWord` 的 **最短转换序列** 中的 **单词数目** 。如果不存在这样的转换序列，返回 0。
>
> 
>
>**示例 1：**
>
>```
>输入：beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
>输出：5
>解释：一个最短转换序列是 "hit" -> "hot" -> "dot" -> "dog" -> "cog", 返回它的长度 5。
>```
>
>**示例 2：**
>
>```
>输入：beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
>输出：0
>解释：endWord "cog" 不在字典中，所以无法进行转换。
>```
>
> 
>
>**提示：**
>
>- `1 <= beginWord.length <= 10`
>- `endWord.length == beginWord.length`
>- `1 <= wordList.length <= 5000`
>- `wordList[i].length == beginWord.length`
>- `beginWord`、`endWord` 和 `wordList[i]` 由小写英文字母组成
>- `beginWord != endWord`
>- `wordList` 中的所有字符串 **互不相同**

### 2.1朴素广搜(逐点扩展)

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

unordered_set<string> vis;
unordered_map<string ,int> dis;

bool bfs(string beginWord, string endWord ,unordered_set <string> &dict )
{
    queue<string> q;
    q.push(beginWord);
    vis.insert(beginWord);
    dis[beginWord] = 1;
    while(!q.empty())
    {
        string word = q.front();
        q.pop();
        for(int i = 0 ; i < word.size() ; i++)
        {
            string temp = word;
            for(char c = 'a' ; c <= 'z' ; c ++)
            {
                char org = word[i];
                temp[i] = c;
                if(dict.count(temp) && !vis.count(temp))
                {
                    q.push(temp);
                    vis.insert(temp);
                    dis[temp] = dis[word] + 1;
                    if(temp == endWord) return true;
                }
                temp[i] = org;
            }
        }
    }
    return false;
}

void reset()
{
    vis.clear();
    dis.clear();
}
int solve(string beginWord, string endWord, vector<string>& wordList)
{
    reset();
    unordered_set<string> dict(wordList.begin(), wordList.end());
    if(bfs(beginWord , endWord , dict))
    {
        return dis[endWord]; 
    }else
    {
        return 0;
    }
}

class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        return solve(beginWord , endWord , wordList);
    }
};
```

### 2.2双向广搜优化(逐层扩展)

```cpp
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int , int> pii;
typedef pair<ll , ll> pll;

int bfs(string beginWord, string endWord ,unordered_set <string> &dict )
{
    if(!dict.count(endWord)) return 0; //不在字典中返回0
    unordered_set<string> vis;
    unordered_set<string> headset , tailset;
    headset.insert(beginWord);
    tailset.insert(endWord);
    int len = 1;  //起始长度
    //两个队列不为空，继续
    while(!headset.empty() && !tailset.empty())
    {
        //从较小的集合开始扩展
        if(headset.size() > tailset.size())
        {
            swap(headset , tailset);
        }
        unordered_set<string> nextLevel;  //下一级扩展的集合
        //开始扩展较小的集合
        for(const string & word : headset)
        {
            string temp = word;
            for(int i = 0 ; i < temp.size() ; i++)
            {
                char org = temp[i];
                for(char c = 'a' ; c <= 'z' ; c ++)
                {
                    temp[i] = c;
                    //如果找到交点 ,则返回答案
                    if(tailset.count(temp)) return len + 1;
                    if(dict.count(temp) && !vis.count(temp))
                    {
                        //扩展下一层
                        nextLevel.insert(temp);
                        vis.insert(temp);
                    }
                }
                temp[i] = org;
            }
        }
        //替换当前层为下一层
        headset = move(nextLevel);
        len ++;
    }
    return 0; //无法找到路径
}

int solve(string beginWord, string endWord, vector<string>& wordList)
{
    unordered_set<string> dict(wordList.begin(), wordList.end());
    return bfs(beginWord , endWord , dict);
}

class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        return solve(beginWord , endWord , wordList);
    }
};
```

