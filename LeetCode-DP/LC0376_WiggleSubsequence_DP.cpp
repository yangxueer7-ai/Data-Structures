/*
 * LeetCode 376. 摆动序列（Wiggle Subsequence）
 *
 * 难度：Medium
 * 算法：动态规划
 * 分类：线性 DP / 双状态 DP / 子序列
 * 关联题目：LC0300 最长递增子序列
 *
 * 【状态定义】
 * up[i] 表示以 nums[i] 结尾，最后一次变化为上升的
 * 最长摆动子序列长度。
 *
 * down[i] 表示以 nums[i] 结尾，最后一次变化为下降的
 * 最长摆动子序列长度。
 *
 * 【初始化】
 * up[i] = down[i] = 1。
 * 单个元素本身就是合法的摆动子序列，
 * 可以作为上升或下降两个方向的共同起点。
 *
 * 【状态转移】
 * 枚举当前元素 nums[i] 之前的所有元素 nums[j]。
 *
 * 情况一：nums[i] > nums[j]
 * 当前变化为上升，必须接在下降状态后面：
 * up[i] = max(up[i], down[j] + 1);
 *
 * 情况二：nums[i] < nums[j]
 * 当前变化为下降，必须接在上升状态后面：
 * down[i] = max(down[i], up[j] + 1);
 *
 * 情况三：nums[i] == nums[j]
 * 差值为零，不满足严格摆动条件，不更新状态。
 *
 * 【遍历顺序】
 * 外层 i 从 1 到 n-1。
 * 内层 j 从 0 到 i-1，枚举所有可能的前驱元素。
 *
 * 【返回值】
 * max(up[n-1], down[n-1])。
 * 本题至少存在一个以最后一个元素结尾的最优摆动子序列，
 * 因此可以直接比较最后一个位置的两个状态。
 *
 * 【易错点】
 * 1. 上升状态必须继承下降状态，反之亦然。
 * 2. 两个状态数组均初始化为 1。
 * 3. 相等的元素不能产生新的摆动。
 * 4. 子序列不要求连续，需要枚举所有可能的前驱。
 * 5. 使用 max 保留当前方向下的最长长度。
 *
 * 【贪心解法补充】
 * 连续上升时保留波峰，连续下降时保留波谷。
 * 通过记录相邻元素差值的正负变化，
 * 可以将时间复杂度优化为 O(n)，空间复杂度优化为 O(1)。
 * 贪心版本已在此前单独归档，本文件仅记录 DP 解法。
 *
 * 【记忆口诀】
 * 单个元素双状态一；
 * 上升继承下降加一；
 * 下降继承上升加一；
 * 相等不动，两态取长。
 *
 * 【复杂度】
 * 时间复杂度：O(n^2)
 * 空间复杂度：O(n)
 *
 * 完成日期：2026.12.04
 * 状态：Accepted
 */

#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int wiggleMaxLength(vector<int>& nums) {
        int n = nums.size();

        vector<int> up(n, 1);
        vector<int> down(n, 1);

        for (int i = 1; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] > nums[j]) {
                    up[i] = max(up[i], down[j] + 1);
                }
                else if (nums[i] < nums[j]) {
                    down[i] = max(down[i], up[j] + 1);
                }
            }
        }

        return max(up[n - 1], down[n - 1]);
    }
};