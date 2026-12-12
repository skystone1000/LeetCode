// ============================================
// 3732. Maximum Product of Three Elements
// After One Replacement
// Difficulty: Medium
// Tags: Array, Math, Greedy, Sorting
// URL:
// https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
// 2 approaches, brute force -> optimal. Each
// block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ============================================

// --------------------------------------------
// Approach 1 of 2: Try Every Pair
// Time: O(n^2) Space: O(1)
// --------------------------------------------
class Solution {
    public long maxProduct(int[] nums) {
        int n = nums.length;
        long best = 0;
        // try every pair of kept values
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                long a = nums[i];
                // only the size matters
                long p = Math.abs(a * nums[j]);
                best = Math.max(best, p);
            }
        }
        // the third becomes 10^5 or -10^5
        return best * 100000;
    }
}

// --------------------------------------------
// Approach 2 of 2: Two Largest Sizes (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------
class Solution {
    public long maxProduct(int[] nums) {
        // the two largest sizes so far
        long first = 0;
        long second = 0;
        for (int x : nums) {
            long size = Math.abs(x);
            if (size > first) {
                // old top moves down
                second = first;
                first = size;
            } else if (size > second) {
                second = size;
            }
        }
        // replaced value fixes sign
        return first * second * 100000;
    }
}
