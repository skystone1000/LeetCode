// ==================================================================
// 3886. Sum of Sortable Integers
// Difficulty: Hard
// Tags: Array, Math, Sorting, Enumeration
// URL: https://leetcode.com/problems/sum-of-sortable-integers/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==================================================================

// ------------------------------------------------------------------
// Approach 1 of 2: Try Every Rotation
// Time: O(n²) Space: O(n)
// ------------------------------------------------------------------
class Solution {
    public int sortableIntegers(int[] nums) {
        int n = nums.length, total = 0;
        // the order every block must reach
        int[] s = nums.clone();
        Arrays.sort(s);
        for (int k = 1; k <= n; k++) {
            if (n % k != 0) continue;
            boolean ok = true;
            for (int i = 0; i < n && ok; i += k) {
                boolean match = false;
                // try every rotation of this block
                for (int r = 0; r < k && !match; r++) {
                    match = true;
                    for (int j = 0; j < k; j++) {
                        if (nums[i + (r + j) % k] != s[i + j]) {
                            match = false;
                            break;
                        }
                    }
                }
                ok = match;
            }
            if (ok) total += k;
        }
        return total;
    }
}

// ------------------------------------------------------------------
// Approach 2 of 2: Count the Drops (optimal)
// Time: O(n · d(n)) Space: O(1)
// ------------------------------------------------------------------
class Solution {
    public int sortableIntegers(int[] nums) {
        int n = nums.length, total = 0;
        for (int k = 1; k <= n; k++) {
            // k must split nums evenly
            if (n % k != 0) continue;
            boolean ok = true;
            int prevMax = 0;
            for (int i = 0; i < n && ok; i += k) {
                int drops = 0, lo = nums[i], hi = nums[i];
                for (int j = i; j < i + k; j++) {
                    // the last cell wraps to the first
                    int next = j + 1 < i + k ? nums[j + 1] : nums[i];
                    if (nums[j] > next) drops++;
                    lo = Math.min(lo, nums[j]);
                    hi = Math.max(hi, nums[j]);
                }
                // one drop at most, no overlap behind
                ok = drops <= 1 && lo >= prevMax;
                prevMax = hi;
            }
            if (ok) total += k;
        }
        return total;
    }
}
