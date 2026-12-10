// ============================================================
// 4044. Count Good Cyclic Rotations
// Difficulty : Medium
// Tags       : Array, Prefix Sum, Sliding Window
// URL        : https://leetcode.com/problems/count-good-cyclic-rotations/
// ============================================================
class Solution {
    public int countGoodRotations(int[] nums) {
        int n = nums.length, h = n / 2;
        // 1e9 * 1e5 = 1e14 — these sums do NOT fit in an int.
        long total = 0, w = 0;
        for (int v : nums) total += v;
        for (int i = 0; i < h; i++) w += nums[i];
        // The halves partition the array, so second = total - w,
        // which turns "w > second" into "2 * w > total".
        int good = 2 * w > total ? 1 : 0;
        for (int j = 1; j < n; j++) {
            // Roll: drop the element that left, add the one that entered.
            w += nums[(j + h - 1) % n] - nums[j - 1];
            if (2 * w > total) good++;
        }
        return good;
    }
}
