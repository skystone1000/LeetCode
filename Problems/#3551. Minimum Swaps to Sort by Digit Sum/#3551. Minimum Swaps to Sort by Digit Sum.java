// ===========================================================================
// 3551. Minimum Swaps to Sort by Digit Sum
// Difficulty: Medium
// Tags: Array, Hash Table, Sorting
// URL: https://leetcode.com/problems/minimum-swaps-to-sort-by-digit-sum/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 2: Swap Each Slot Into Place
// Time: O(n²) Space: O(n)
// ---------------------------------------------------------------------------
class Solution {
    public int minSwaps(int[] nums) {
        int n = nums.length;
        // the order we are aiming for
        Integer[] want = new Integer[n];
        for (int i = 0; i < n; ++i) want[i] = nums[i];
        Arrays.sort(want, (a, b) -> {
            int sa = digitSum(a), sb = digitSum(b);
            return sa != sb ? Integer.compare(sa, sb) : Integer.compare(a, b);
        });
        int[] cur = nums.clone();
        int swaps = 0;
        for (int i = 0; i < n; ++i) {
            if (cur[i] == want[i]) continue;
            // search for the value that belongs here
            int j = i + 1;
            while (cur[j] != want[i]) ++j;
            int t = cur[i];
            cur[i] = cur[j];
            cur[j] = t;
            ++swaps;
        }
        return swaps;
    }

    private int digitSum(int x) {
        int s = 0;
        for (; x > 0; x /= 10) s += x % 10;
        return s;
    }
}

// ---------------------------------------------------------------------------
// Approach 2 of 2: Count the Cycles (optimal)
// Time: O(n log n) Space: O(n)
// ---------------------------------------------------------------------------
class Solution {
    public int minSwaps(int[] nums) {
        int n = nums.length;
        int[] sum = new int[n];
        for (int i = 0; i < n; ++i) {
            for (int x = nums[i]; x > 0; x /= 10) sum[i] += x % 10;
        }
        // indices, by digit sum, then by value
        Integer[] order = new Integer[n];
        for (int i = 0; i < n; ++i) order[i] = i;
        Arrays.sort(order, (a, b) -> sum[a] != sum[b]
                ? Integer.compare(sum[a], sum[b])
                : Integer.compare(nums[a], nums[b]));
        // target[i]: where nums[i] must end up
        int[] target = new int[n];
        for (int k = 0; k < n; ++k) target[order[k]] = k;
        boolean[] seen = new boolean[n];
        int cycles = 0;
        for (int i = 0; i < n; ++i) {
            if (seen[i]) continue;
            // a new cycle: walk it once
            ++cycles;
            for (int j = i; !seen[j]; j = target[j]) seen[j] = true;
        }
        // a cycle of length k takes k - 1 swaps
        return n - cycles;
    }
}
