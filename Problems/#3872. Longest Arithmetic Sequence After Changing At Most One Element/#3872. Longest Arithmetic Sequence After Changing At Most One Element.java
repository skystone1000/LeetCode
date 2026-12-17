// =============================================================================================
// 3872. Longest Arithmetic Sequence After Changing At Most One Element
// Difficulty: Medium
// Tags: Array, Enumeration
// URL:
// https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// =============================================================================================

// ---------------------------------------------------------------------------------------------
// Approach 1 of 2: Try Every Replacement
// Time: O(n^2) Space: O(1)
// ---------------------------------------------------------------------------------------------
class Solution {
    public int longestArithmetic(int[] nums) {
        int n = nums.length;
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            int original = nums[i];
            // values worth trying at i
            List<Integer> candidates = new ArrayList<>();
            candidates.add(original);
            // keep the step on the left going
            if (i >= 2) candidates.add(2 * nums[i - 1] - nums[i - 2]);
            // keep the step on the right going
            if (i + 2 < n) candidates.add(2 * nums[i + 1] - nums[i + 2]);
            // sit halfway between both neighbors
            if (i > 0 && i < n - 1) {
                int total = nums[i - 1] + nums[i + 1];
                if (total % 2 == 0) candidates.add(total / 2);
            }
            // rescan the whole array for each value
            for (int value : candidates) {
                nums[i] = value;
                best = Math.max(best, longestRun(nums));
            }
            nums[i] = original;
        }
        return best;
    }

    // longest arithmetic subarray as it stands
    private int longestRun(int[] nums) {
        int best = 2;
        int length = 2;
        for (int j = 2; j < nums.length; j++) {
            // same step as before? the run grows
            if (nums[j] - nums[j - 1] == nums[j - 1] - nums[j - 2]) {
                length++;
            } else {
                length = 2;
            }
            best = Math.max(best, length);
        }
        return best;
    }
}

// ---------------------------------------------------------------------------------------------
// Approach 2 of 2: Left and Right Runs (optimal)
// Time: O(n) Space: O(n)
// ---------------------------------------------------------------------------------------------
class Solution {
    public int longestArithmetic(int[] nums) {
        int n = nums.length;
        // left[i]: longest run ending at i
        int[] left = new int[n];
        Arrays.fill(left, 2);
        left[0] = 1;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }
        // right[i]: longest run starting at i
        int[] right = new int[n];
        Arrays.fill(right, 2);
        right[n - 1] = 1;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // nums[i] sticks to the run on its left
            if (i > 0) best = Math.max(best, left[i - 1] + 1);
            // or to the run on its right
            if (i < n - 1) best = Math.max(best, right[i + 1] + 1);
            // or sits halfway between its neighbors
            if (i > 0 && i < n - 1) {
                int gap = nums[i + 1] - nums[i - 1];
                if (gap % 2 == 0) {
                    int step = gap / 2;
                    // whole left run if its step matches
                    int leftLen = 1;
                    if (i >= 2 && nums[i - 1] - nums[i - 2] == step) leftLen = left[i - 1];
                    // whole right run if its step matches
                    int rightLen = 1;
                    if (i + 2 < n && nums[i + 2] - nums[i + 1] == step) rightLen = right[i + 1];
                    best = Math.max(best, leftLen + 1 + rightLen);
                }
            }
        }
        return best;
    }
}
