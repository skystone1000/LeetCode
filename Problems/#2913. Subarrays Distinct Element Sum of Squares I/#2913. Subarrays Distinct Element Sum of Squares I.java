// =======================================================================
// 2913. Subarrays Distinct Element Sum of Squares I
// Difficulty: Easy
// Tags: Array, Hash Table, Binary Indexed Tree, Segment Tree
// URL:
// https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-i/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =======================================================================

// -----------------------------------------------------------------------
// Approach 1 of 2: Rebuild a Set per Subarray
// Time: O(n³) Space: O(n)
// -----------------------------------------------------------------------
class Solution {
    public int sumCounts(List<Integer> nums) {
        int n = nums.size(), total = 0;
        // every start i, then every end j
        for (int i = 0; i < n; i++) {
            for (int j = i; j < n; j++) {
                // rebuild the set of nums[i..j]
                Set<Integer> seen = new HashSet<>(nums.subList(i, j + 1));
                int d = seen.size();
                total += d * d;
            }
        }
        return total;
    }
}

// -----------------------------------------------------------------------
// Approach 2 of 2: Grow the Window From Each Start (optimal)
// Time: O(n²) Space: O(1)
// -----------------------------------------------------------------------
class Solution {
    public int sumCounts(List<Integer> nums) {
        int n = nums.size(), total = 0;
        for (int i = 0; i < n; i++) {
            // values are 1..100: 101 flags
            boolean[] seen = new boolean[101];
            int distinct = 0;
            // grow the window right
            for (int j = i; j < n; j++) {
                int v = nums.get(j);
                // a new value adds one
                if (!seen[v]) {
                    seen[v] = true;
                    distinct++;
                }
                // nums[i..j] ends here
                total += distinct * distinct;
            }
        }
        return total;
    }
}
