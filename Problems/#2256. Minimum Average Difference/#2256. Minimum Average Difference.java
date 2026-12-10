// ==================================================
// 2256. Minimum Average Difference
// Difficulty: Medium
// Tags: Array, Prefix Sum
// URL:
// https://leetcode.com/problems/minimum-average-difference/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ==================================================

// --------------------------------------------------
// Approach 1 of 2: Brute Force
// Time: O(n²) Space: O(1)
// --------------------------------------------------
class Solution {
    public int minimumAverageDifference(int[] nums) {
        int n = nums.length;
        int best = 0;
        long bestDiff = Long.MAX_VALUE;
        for (int i = 0; i < n; i++) {
            // add up the first i + 1 values
            long left = 0;
            for (int k = 0; k <= i; k++) {
                left += nums[k];
            }
            // add up the rest
            long right = 0;
            for (int k = i + 1; k < n; k++) {
                right += nums[k];
            }
            long leftAvg = left / (i + 1);
            // an empty right side averages 0
            long rightAvg = 0;
            if (i < n - 1) {
                rightAvg = right / (n - i - 1);
            }
            long diff = Math.abs(leftAvg - rightAvg);
            // strictly smaller keeps the first index
            if (diff < bestDiff) {
                bestDiff = diff;
                best = i;
            }
        }
        return best;
    }
}

// --------------------------------------------------
// Approach 2 of 2: Running Prefix Sum (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------------
class Solution {
    public int minimumAverageDifference(int[] nums) {
        int n = nums.length;
        // the sum of every value
        long total = 0;
        for (int x : nums) {
            total += x;
        }
        int best = 0;
        long bestDiff = Long.MAX_VALUE;
        long left = 0;
        for (int i = 0; i < n; i++) {
            // grow the left sum by one value
            left += nums[i];
            long right = total - left;
            long leftAvg = left / (i + 1);
            // an empty right side averages 0
            long rightAvg = 0;
            if (i < n - 1) {
                rightAvg = right / (n - i - 1);
            }
            long diff = Math.abs(leftAvg - rightAvg);
            // strictly smaller keeps the first index
            if (diff < bestDiff) {
                bestDiff = diff;
                best = i;
            }
        }
        return best;
    }
}
