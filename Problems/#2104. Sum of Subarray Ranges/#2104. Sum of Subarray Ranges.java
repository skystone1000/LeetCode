// ===============================================================================
// 2104. Sum of Subarray Ranges
// Difficulty: Medium
// Tags: Array, Stack, Monotonic Stack
// URL: https://leetcode.com/problems/sum-of-subarray-ranges/
// 3 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===============================================================================

// -------------------------------------------------------------------------------
// Approach 1 of 3: Check Every Subarray
// Time: O(n³) Space: O(1)
// -------------------------------------------------------------------------------
class Solution {
    public long subArrayRanges(int[] nums) {
        int n = nums.length;
        long total = 0;
        // every start and every end
        for (int start = 0; start < n; start++) {
            for (int end = start; end < n; end++) {
                // scan the subarray for its extremes
                int big = nums[start];
                int small = nums[start];
                for (int k = start; k <= end; k++) {
                    big = Math.max(big, nums[k]);
                    small = Math.min(small, nums[k]);
                }
                total += (long) big - small;
            }
        }
        return total;
    }
}

// -------------------------------------------------------------------------------
// Approach 2 of 3: Grow From Each Start
// Time: O(n²) Space: O(1)
// -------------------------------------------------------------------------------
class Solution {
    public long subArrayRanges(int[] nums) {
        int n = nums.length;
        long total = 0;
        for (int start = 0; start < n; start++) {
            int big = nums[start];
            int small = nums[start];
            // grow the end one step at a time
            for (int end = start; end < n; end++) {
                // only the new number can change
                // them
                big = Math.max(big, nums[end]);
                small = Math.min(small, nums[end]);
                total += (long) big - small;
            }
        }
        return total;
    }
}

// -------------------------------------------------------------------------------
// Approach 3 of 3: Monotonic Stack Counting (optimal)
// Time: O(n) Space: O(n)
// -------------------------------------------------------------------------------
class Solution {
    private long sumOfMaximums(int[] nums) {
        int n = nums.length;
        long total = 0;
        // indexes whose values fall from bottom to top
        Deque<Integer> stack = new ArrayDeque<>();
        for (int i = 0; i <= n; i++) {
            // a bigger number, or the end, pops the top
            while (!stack.isEmpty() && (i == n || nums[stack.peek()] < nums[i])) {
                int mid = stack.pop();
                int left = -1;
                if (!stack.isEmpty()) {
                    left = stack.peek();
                }
                // mid is the largest in this many subarrays
                long count = (long) (mid - left) * (i - mid);
                total += nums[mid] * count;
            }
            stack.push(i);
        }
        return total;
    }

    public long subArrayRanges(int[] nums) {
        // the smallest is the largest once signs flip
        int[] flipped = new int[nums.length];
        for (int k = 0; k < nums.length; k++) {
            flipped[k] = -nums[k];
        }
        return sumOfMaximums(nums) + sumOfMaximums(flipped);
    }
}
