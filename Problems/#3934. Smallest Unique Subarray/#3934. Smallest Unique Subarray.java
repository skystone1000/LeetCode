// ================================================================================
// 3934. Smallest Unique Subarray
// Difficulty: Hard
// Tags: Array, Hash Table, Binary Search, Rolling Hash, Suffix Array, Hash
// Function
// URL: https://leetcode.com/problems/smallest-unique-subarray/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ================================================================================

// --------------------------------------------------------------------------------
// Approach 1 of 2: Count Every Length
// Time: O(n³) Space: O(n²)
// --------------------------------------------------------------------------------
class Solution {
    public int smallestUniqueSubarray(int[] nums) {
        int n = nums.length;
        // try every length, shortest first
        for (int len = 1; len <= n; len++) {
            Map<String, Integer> count = new HashMap<>();
            // count every subarray of this length
            for (int i = 0; i + len <= n; i++) {
                String key = Arrays.toString(Arrays.copyOfRange(nums, i, i + len));
                count.put(key, count.getOrDefault(key, 0) + 1);
            }
            // one seen exactly once is unique
            for (int seen : count.values()) {
                if (seen == 1) {
                    return len;
                }
            }
        }
        return n;
    }
}

// --------------------------------------------------------------------------------
// Approach 2 of 2: Binary Search on Length (optimal)
// Time: O(n log n) Space: O(n)
// --------------------------------------------------------------------------------
class Solution {
    public int smallestUniqueSubarray(int[] nums) {
        int lo = 1;
        int hi = nums.length;
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hasUnique(nums, mid)) {
                // mid works, so try shorter
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }

    private boolean hasUnique(int[] nums, int len) {
        long base = 100007;
        long mod = 10000000000037L;
        // base to the power len
        long power = 1;
        for (int k = 0; k < len; k++) {
            power = power * base % mod;
        }
        Map<Long, Integer> count = new HashMap<>();
        long h = 0;
        for (int i = 0; i < nums.length; i++) {
            // add nums[i] on the right
            h = (h * base + nums[i]) % mod;
            if (i >= len) {
                // drop the number that left
                h = (h - nums[i - len] * power % mod + mod) % mod;
            }
            if (i >= len - 1) {
                count.put(h, count.getOrDefault(h, 0) + 1);
            }
        }
        // a hash seen once is a unique window
        for (int seen : count.values()) {
            if (seen == 1) {
                return true;
            }
        }
        return false;
    }
}
