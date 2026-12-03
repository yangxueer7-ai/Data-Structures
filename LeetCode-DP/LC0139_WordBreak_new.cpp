/*
 * LeetCode 139. 单词拆分（Word Break）
 *
 * 难度：Medium
 * 算法：动态规划 + 哈希集合
 * 分类：字符串划分型 DP
 *
 * 【状态定义】
 * dp[i] 表示字符串 s 的前 i 个字符能否被字典中的单词完整拆分。
 *
 * 【初始化】
 * dp[0] = true，空字符串可以合法拆分。
 * 其余状态初始化为 false。
 *
 * 【状态转移】
 * 枚举切分位置 j，将前 i 个字符分为两部分：
 * 1. s[0...j-1]：已经能够合法拆分的前缀。
 * 2. s[j...i-1]：需要存在于字典中的最后一个单词。
 *
 * 当 dp[j] 为 true，且 s.substr(j, i-j) 存在于字典中时，
 * dp[i] = true，并结束当前切分位置的枚举。
 *
 * 【遍历顺序】
 * 外层 i 从 1 到 n，正序遍历。
 * 内层 j 从 0 到 i-1，枚举所有可能的切分位置。
 *
 * 【返回值】
 * dp[n]，即整个字符串能否合法拆分。
 *
 * 【易错点】
 * 1. dp[0] 必须初始化为 true。
 * 2. 内层循环 j 必须从 0 开始，否则无法利用初始状态。
 * 3. substr(j, i-j) 的第二个参数是截取长度，而不是结束下标。
 * 4. 本题只判断是否存在合法方案，找到后即可 break。
 *
 * 【记忆口诀】
 * 空串可拆分，切点从零起；
 * 前缀能拆分，末尾是单词；
 * 两者同时真，当前即可行。
 *
 * 【复杂度】
 * 时间复杂度：O(n^3 + L)，按哈希查找的期望复杂度分析。
 * 空间复杂度：O(n + L)。
 * L 为字典中所有单词的字符总数。
 *
 * 完成日期：2026.12.03
 * 状态：Accepted
 */

#include <vector>
#include <string>
#include <unordered_set>
using namespace std;

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        int n = s.size();

        unordered_set<string> st(
            wordDict.begin(), wordDict.end());

        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                if (dp[j] && st.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};