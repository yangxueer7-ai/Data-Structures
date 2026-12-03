/*
 * LeetCode 673. 最长递增子序列的个数
 * (Number of Longest Increasing Subsequence)
 *
 * 难度：Medium
 * 算法：动态规划
 * 分类：线性 DP / 最优方案计数
 * 关联题目：LC0300 最长递增子序列
 *
 * 【状态定义】
 * dp[i] 表示以 nums[i] 结尾的最长递增子序列长度。
 * cnt[i] 表示以 nums[i] 结尾且长度为 dp[i] 的子序列个数。
 *
 * 【初始化】
 * dp[i] = 1，cnt[i] = 1。
 * 每个元素自身都能构成长度为 1 的递增子序列，
 * 且只有一种选择方案。
 *
 * 【状态转移】
 * 当 nums[i] > nums[j] 时，当前元素可以接在 nums[j] 后面。
 *
 * 情况一：发现更长的递增子序列
 * dp[j] + 1 > dp[i]
 * dp[i] = dp[j] + 1;
 * cnt[i] = cnt[j];
 * 原有较短方案全部淘汰，直接覆盖方案数量。
 *
 * 情况二：发现相同长度的递增子序列
 * dp[j] + 1 == dp[i]
 * cnt[i] += cnt[j];
 * 新旧方案长度相同，因此累加方案数量。
 *
 * 情况三：发现更短的递增子序列
 * dp[j] + 1 < dp[i]
 * 不进行任何更新。
 *
 * 【遍历顺序】
 * 外层 i 从 1 到 n-1。
 * 内层 j 从 0 到 i-1，枚举所有可能的前驱元素。
 * 内层循环结束后，使用 dp[i] 更新全局最长长度 maxLen。
 *
 * 【返回值】
 * 遍历所有位置，将满足 dp[i] == maxLen 的 cnt[i] 累加。
 *
 * 【易错点】
 * 1. 判断递增关系时比较 nums[i] 和 nums[j]，而不是 dp。
 * 2. 子序列不要求连续，不能使用 i-j+1 计算长度。
 * 3. 发现更长方案时，必须同时更新 dp[i] 和 cnt[i]。
 * 4. 更长与等长的判断使用 if...else if，防止重复计数。
 * 5. maxLen 表示长度，不是数组下标。
 * 6. 不能直接返回 cnt[n-1] 或 cnt 数组的最大值。
 *
 * 【记忆口诀】
 * 最长长度用 dp，方案计数用 cnt；
 * 更长覆盖，等长累加；
 * 更短忽略，最长汇总。
 *
 * 【复杂度】
 * 时间复杂度：O(n^2)
 * 空间复杂度：O(n)
 *
 * 完成日期：2026.12.03
 * 状态：Accepted
 */

#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int findNumberOfLIS(vector<int>& nums) {
        int n = nums.size();

        vector<int> dp(n, 1);
        vector<int> cnt(n, 1);

        int maxLen = 1;

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] > nums[j]) {
                    if (dp[j] + 1 > dp[i]) {
                        dp[i] = dp[j] + 1;
                        cnt[i] = cnt[j];
                    }
                    else if (dp[j] + 1 == dp[i]) {
                        cnt[i] += cnt[j];
                    }
                }
            }

            maxLen = max(maxLen, dp[i]);
        }

        int ans = 0;

        for (int i = 0; i < n; i++) {
            if (dp[i] == maxLen) {
                ans += cnt[i];
            }
        }

        return ans;
    }
};