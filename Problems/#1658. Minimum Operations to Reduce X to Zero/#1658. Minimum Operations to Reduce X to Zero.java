// ============================================================
// 1658. Minimum Operations to Reduce X to Zero
// Difficulty : Medium
// Tags       : Array, Hash Table, Binary Search, Sliding Window, Prefix Sum
// URL        : https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/
// ============================================================
class Solution {
    public int minOperations(int[] nums, int x) {
        int n = nums.length;
        long total = 0;
        for (int v : nums) total += v;
        // Removing a prefix and a suffix leaves a contiguous middle block whose
        // sum must be total - x. Fewest removed == longest kept.
        long target = total - x;
        if (target < 0) return -1;   // the whole array is smaller than x
        if (target == 0) return n;   // keep nothing: every element must go
        int best = -1, left = 0;
        long sum = 0;
        for (int right = 0; right < n; ++right) {
            sum += nums[right];                          // widen on the right
            while (sum > target) sum -= nums[left++];    // all values positive
            if (sum == target) best = Math.max(best, right - left + 1);
        }
        return best < 0 ? -1 : n - best;
    }
}
