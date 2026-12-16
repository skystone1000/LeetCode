// ==================================================================================
// 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
// Difficulty: Medium
// Tags: Array, Dynamic Programming
// URL:
// https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
// 4 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==================================================================================

// ----------------------------------------------------------------------------------
// Approach 1 of 4: Recount Every Run
// Time: O(n^2) Space: O(n)
// ----------------------------------------------------------------------------------
class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // run ending just before i
            int left = 0;
            if (i > 0) left = endLen(nums, i - 1);
            // run starting just after i
            int right = 0;
            if (i < n - 1) right = startLen(nums, i + 1);
            // nums[i] joins both runs if they fit together
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                best = Math.max(best, left + 1 + right);
            } else {
                best = Math.max(best, Math.max(left, right) + 1);
            }
        }
        return best;
    }

    // longest non-decreasing run ending at i
    private int endLen(int[] nums, int i) {
        // first element, or a drop: the run is just nums[i]
        if (i == 0 || nums[i - 1] > nums[i]) return 1;
        return endLen(nums, i - 1) + 1;
    }

    // longest non-decreasing run starting at i
    private int startLen(int[] nums, int i) {
        // last element, or a drop: the run is just nums[i]
        if (i == nums.length - 1 || nums[i] > nums[i + 1]) return 1;
        return startLen(nums, i + 1) + 1;
    }
}

// ----------------------------------------------------------------------------------
// Approach 2 of 4: Remember Every Run
// Time: O(n) Space: O(n)
// ----------------------------------------------------------------------------------
class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        // -1 means not solved yet
        int[] endMemo = new int[n];
        int[] startMemo = new int[n];
        Arrays.fill(endMemo, -1);
        Arrays.fill(startMemo, -1);
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // run ending just before i
            int left = 0;
            if (i > 0) left = endLen(nums, i - 1, endMemo);
            // run starting just after i
            int right = 0;
            if (i < n - 1) right = startLen(nums, i + 1, startMemo);
            // nums[i] joins both runs if they fit together
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                best = Math.max(best, left + 1 + right);
            } else {
                best = Math.max(best, Math.max(left, right) + 1);
            }
        }
        return best;
    }

    // longest non-decreasing run ending at i
    private int endLen(int[] nums, int i, int[] memo) {
        // solved already? return the stored answer
        if (memo[i] != -1) return memo[i];
        // first element, or a drop: the run is just nums[i]
        if (i == 0 || nums[i - 1] > nums[i]) {
            memo[i] = 1;
        } else {
            memo[i] = endLen(nums, i - 1, memo) + 1;
        }
        return memo[i];
    }

    // longest non-decreasing run starting at i
    private int startLen(int[] nums, int i, int[] memo) {
        // solved already? return the stored answer
        if (memo[i] != -1) return memo[i];
        // last element, or a drop: the run is just nums[i]
        if (i == nums.length - 1 || nums[i] > nums[i + 1]) {
            memo[i] = 1;
        } else {
            memo[i] = startLen(nums, i + 1, memo) + 1;
        }
        return memo[i];
    }
}

// ----------------------------------------------------------------------------------
// Approach 3 of 4: Prefix and Suffix Arrays
// Time: O(n) Space: O(n)
// ----------------------------------------------------------------------------------
class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        // pref[i]: longest non-decreasing run ending at i
        int[] pref = new int[n];
        Arrays.fill(pref, 1);
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] <= nums[i]) pref[i] = pref[i - 1] + 1;
        }
        // suff[i]: longest non-decreasing run starting at i
        int[] suff = new int[n];
        Arrays.fill(suff, 1);
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) suff[i] = suff[i + 1] + 1;
        }
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // run ending just before i
            int left = 0;
            if (i > 0) left = pref[i - 1];
            // run starting just after i
            int right = 0;
            if (i < n - 1) right = suff[i + 1];
            // nums[i] joins both runs if they fit together
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                best = Math.max(best, left + 1 + right);
            } else {
                best = Math.max(best, Math.max(left, right) + 1);
            }
        }
        return best;
    }
}

// ----------------------------------------------------------------------------------
// Approach 4 of 4: Previous Run Length (optimal)
// Time: O(n) Space: O(1)
// ----------------------------------------------------------------------------------
class Solution {
    public int longestSubarray(int[] nums) {
        int n = nums.length;
        int best = 1;
        // length of the run just before the current one
        int prevLen = 0;
        int start = 0;
        while (start < n) {
            // grow the run while it never goes down
            int end = start;
            while (end + 1 < n && nums[end] <= nums[end + 1]) end++;
            int runLen = end - start + 1;
            // replace a neighbor to extend this run by one
            best = Math.max(best, Math.min(n, runLen + 1));
            if (start > 0) {
                // replace the last number of the previous run?
                boolean fixLast = prevLen == 1 || nums[start - 2] <= nums[start];
                // or the first number of this run?
                boolean fixFirst = runLen == 1 || nums[start - 1] <= nums[start + 1];
                // either one joins both runs into one
                if (fixLast || fixFirst) best = Math.max(best, prevLen + runLen);
            }
            prevLen = runLen;
            start = end + 1;
        }
        return best;
    }
}
