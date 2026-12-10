// ==================================================================
// 2567. Minimum Score by Changing Two Elements
// Difficulty: Medium
// Tags: Array, Greedy, Sorting
// URL:
// https://leetcode.com/problems/minimum-score-by-changing-two-elements/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==================================================================

// ------------------------------------------------------------------
// Approach 1 of 2: Try Every Pair
// Time: O(n³) Space: O(1)
// ------------------------------------------------------------------
class Solution {
    public int minimizeSum(int[] nums) {
        int n = nums.length;
        int best = Integer.MAX_VALUE;
        // try every pair of positions to change
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                // the range of the numbers we keep
                int smallest = Integer.MAX_VALUE;
                int largest = Integer.MIN_VALUE;
                for (int k = 0; k < n; k++) {
                    if (k != i && k != j) {
                        smallest = Math.min(smallest, nums[k]);
                        largest = Math.max(largest, nums[k]);
                    }
                }
                best = Math.min(best, largest - smallest);
            }
        }
        return best;
    }
}

// ------------------------------------------------------------------
// Approach 2 of 2: Sort and Trim the Ends (optimal)
// Time: O(n log n) Space: O(1)
// ------------------------------------------------------------------
class Solution {
    public int minimizeSum(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        // change the two smallest numbers
        int changeLow = nums[n - 1] - nums[2];
        // change the two largest numbers
        int changeHigh = nums[n - 3] - nums[0];
        // change the smallest and the largest
        int changeBoth = nums[n - 2] - nums[1];
        return Math.min(changeLow, Math.min(changeHigh, changeBoth));
    }
}
