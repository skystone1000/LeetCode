// =====================================================================
// 3364. Minimum Positive Sum Subarray
// Difficulty: Easy
// Tags: Array, Sliding Window, Prefix Sum
// URL: https://leetcode.com/problems/minimum-positive-sum-subarray/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =====================================================================

// ---------------------------------------------------------------------
// Approach 1 of 2: Sum Every Window
// Time: O(n³) Space: O(1)
// ---------------------------------------------------------------------
class Solution {
    public int minimumSumSubarray(List<Integer> nums, int l, int r) {
        int n = nums.size();
        int best = Integer.MAX_VALUE;
        // every start and every allowed size
        for (int start = 0; start < n; start++) {
            for (int size = l; size <= r && start + size <= n; size++) {
                // add up the window from scratch
                int total = 0;
                for (int i = start; i < start + size; i++) {
                    total += nums.get(i);
                }
                if (total > 0) {
                    best = Math.min(best, total);
                }
            }
        }
        if (best == Integer.MAX_VALUE) {
            return -1;
        }
        return best;
    }
}

// ---------------------------------------------------------------------
// Approach 2 of 2: Sliding Window per Size (optimal)
// Time: O(n²) Space: O(1)
// ---------------------------------------------------------------------
class Solution {
    public int minimumSumSubarray(List<Integer> nums, int l, int r) {
        int n = nums.size();
        int best = Integer.MAX_VALUE;
        // one sliding pass for every size
        for (int size = l; size <= r; size++) {
            int total = 0;
            for (int i = 0; i < n; i++) {
                // the new right end joins
                total += nums.get(i);
                // the old left end leaves
                if (i >= size) {
                    total -= nums.get(i - size);
                }
                // a full window, sum above zero
                if (i >= size - 1 && total > 0) {
                    best = Math.min(best, total);
                }
            }
        }
        if (best == Integer.MAX_VALUE) {
            return -1;
        }
        return best;
    }
}
