// ============================================================
// 4044. Count Good Cyclic Rotations
// Difficulty : Medium
// Tags       : Array, Prefix Sum, Sliding Window
// URL        : https://leetcode.com/problems/count-good-cyclic-rotations/
// ============================================================
class Solution {
public:
    int countGoodRotations(vector<int>& nums) {
        int n = nums.size(), h = n / 2;
        // 1e9 * 1e5 = 1e14 — these sums do NOT fit in an int.
        long long total = 0, w = 0;
        for (int i = 0; i < n; ++i) total += nums[i];
        for (int i = 0; i < h; ++i) w += nums[i];
        // The halves partition the array, so second = total - w,
        // which turns "w > second" into "2 * w > total".
        int good = 2 * w > total;
        for (int j = 1; j < n; ++j) {
            // Roll: drop the element that left, add the one that entered.
            w += nums[(j + h - 1) % n] - nums[j - 1];
            good += 2 * w > total;
        }
        return good;
    }
};
