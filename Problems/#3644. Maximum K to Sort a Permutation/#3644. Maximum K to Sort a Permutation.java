// ==================================================================
// 3644. Maximum K to Sort a Permutation
// Difficulty: Medium
// Tags: Array, Bit Manipulation
// URL:
// https://leetcode.com/problems/maximum-k-to-sort-a-permutation/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==================================================================

// ------------------------------------------------------------------
// Approach 1 of 3: Try Every k
// Time: O(n³) Space: O(n)
// ------------------------------------------------------------------
class Solution {
    private int[] parent;

    private int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }

    public int sortPermutation(int[] nums) {
        int n = nums.length;
        boolean sorted = true;
        for (int i = 0; i < n; i++) if (nums[i] != i) sorted = false;
        if (sorted) return 0;
        // try the largest k first
        for (int k = n - 1; k > 0; k--) {
            parent = new int[n];
            for (int i = 0; i < n; i++) parent[i] = i;
            // join values a swap may connect
            for (int i = 0; i < n; i++)
                for (int j = i + 1; j < n; j++)
                    if ((nums[i] & nums[j]) == k)
                        parent[find(nums[i])] = find(nums[j]);
            // each index must reach its value
            boolean ok = true;
            for (int i = 0; i < n; i++)
                if (find(i) != find(nums[i])) ok = false;
            if (ok) return k;
        }
        // 0 swaps with anything
        return 0;
    }
}

// ------------------------------------------------------------------
// Approach 2 of 3: Test k on the Misplaced
// Time: O(n²) Space: O(n)
// ------------------------------------------------------------------
class Solution {
    public int sortPermutation(int[] nums) {
        int n = nums.length;
        // the values that must move
        List<Integer> bad = new ArrayList<>();
        for (int i = 0; i < n; i++)
            if (nums[i] != i) bad.add(nums[i]);
        if (bad.isEmpty()) return 0;
        // try the largest k first
        for (int k = n - 1; k > 0; k--) {
            boolean fits = true;
            // k must fit inside each one
            for (int x : bad)
                if ((x & k) != k) fits = false;
            if (fits) return k;
        }
        return 0;
    }
}

// ------------------------------------------------------------------
// Approach 3 of 3: AND the Misplaced Values (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------------------------
class Solution {
    public int sortPermutation(int[] nums) {
        int k = -1;
        // AND of the misplaced values
        for (int i = 0; i < nums.length; i++) {
            if (nums[i] != i) k &= nums[i];
        }
        // nothing moved: already sorted
        return k == -1 ? 0 : k;
    }
}
