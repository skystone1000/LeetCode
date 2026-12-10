// ============================================================
// 3903. Smallest Stable Index I
// Difficulty : Easy
// Tags       : Array, Prefix Sum
// URL        : https://leetcode.com/problems/smallest-stable-index-i/
// ============================================================
class Solution {
    public int firstStableIndex(int[] nums, int k) {
        int n = nums.length;
        // Backward pass: suf[i] = the minimum of nums[i..n-1].
        int[] suf = new int[n];
        suf[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--)
            suf[i] = Math.min(nums[i], suf[i + 1]);
        // Forward pass: carry the running max of nums[0..i].
        // Both halves of the score are now O(1) to read.
        int mx = nums[0];
        for (int i = 0; i < n; i++) {
            mx = Math.max(mx, nums[i]);
            if (mx - suf[i] <= k) return i;
        }
        return -1;
    }
}
