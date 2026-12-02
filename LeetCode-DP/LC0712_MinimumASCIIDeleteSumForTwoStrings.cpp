/*
 * LeetCode 712. 两个字符串的最小 ASCII 删除和
 *
 * 算法：双序列动态规划（带权重的最小代价）
 * 难度：Medium
 *
 * 状态定义：
 * dp[i][j] 表示使 s1 的前 i 个字符与 s2 的前 j 个字符
 * 变成相同字符串所需的最小 ASCII 删除和。
 *
 * 初始化：
 * 当其中一个字符串为空时，需要删除另一个字符串的全部字符。
 * dp[i][0] = dp[i-1][0] + s1[i-1]
 * dp[0][j] = dp[0][j-1] + s2[j-1]
 * 本质上是计算字符 ASCII 值的前缀和。
 *
 * 状态转移：
 * 1. 末尾字符相等，无需删除：
 *    dp[i][j] = dp[i-1][j-1]
 * 2. 末尾字符不等，分别计算两种删除方案的代价：
 *    dp[i][j] = min(dp[i-1][j] + s1[i-1],
 *                   dp[i][j-1] + s2[j-1])
 *
 * 与 LC0583 的区别：
 * LC0583 删除一个字符的代价固定为 1；
 * LC0712 删除一个字符的代价为该字符的 ASCII 值。
 * 因此必须分别计算两种总代价之后再取最小值。
 *
 * 易错点：
 * char 类型参与整数运算时会自动进行整型提升，
 * 直接使用 s1[i-1] 即可，不需要额外添加单引号。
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
    int minimumDeleteSum(string s1, string s2) {
        int m = s1.length();
        int n = s2.length();

        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (int i = 1; i <= m; i++) {
            dp[i][0] = dp[i - 1][0] + s1[i - 1];
        }

        for (int j = 1; j <= n; j++) {
            dp[0][j] = dp[0][j - 1] + s2[j - 1];
        }

        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                }
                else {
                    dp[i][j] = min(dp[i - 1][j] + s1[i - 1],
                        dp[i][j - 1] + s2[j - 1]);
                }
            }
        }

        return dp[m][n];
    }
};