/*
 * LeetCode 583. 两个字符串的删除操作
 *
 * 算法：双序列动态规划（直接求最小代价）
 * 难度：Medium
 *
 * 状态定义：
 * dp[i][j] 表示使 word1 的前 i 个字符与 word2 的前 j 个字符
 * 变成相同字符串所需要的最少删除次数。
 *
 * 初始化：
 * dp[i][0] = i，删除 word1 前 i 个字符。
 * dp[0][j] = j，删除 word2 前 j 个字符。
 *
 * 状态转移：
 * 1. 末尾字符相等：
 *    dp[i][j] = dp[i-1][j-1]
 * 2. 末尾字符不等：
 *    dp[i][j] = min(dp[i-1][j], dp[i][j-1]) + 1
 *
 * 遍历顺序：i、j 均从 1 开始正序遍历。
 *
 * 注意：
 * i、j 表示前缀长度，字符下标应为 i-1、j-1。
 * 本方法直接求删除次数，无需借助 LCS。
 *
 * 时间复杂度：O(mn)
 * 空间复杂度：O(mn)
 */

#include <vector>
#include <string>
#include <algorithm>
using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();

        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (int i = 1; i <= m; i++) {
            dp[i][0] = i;
        }

        for (int j = 1; j <= n; j++) {
            dp[0][j] = j;
        }

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (word1[i - 1] == word2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
                else {
                    dp[i][j] = min(dp[i - 1][j],
                        dp[i][j - 1]) + 1;
                }
            }
        }

        return dp[m][n];
    }
};