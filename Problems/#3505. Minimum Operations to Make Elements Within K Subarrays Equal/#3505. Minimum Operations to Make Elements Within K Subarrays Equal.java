// ===========================================================
// 3505. Minimum Operations to Make Elements Within K
// Subarrays Equal
// Difficulty: Hard
// Tags: Array, Sliding Window, Heap (Priority Queue), Dynamic
// Programming, Hash Table, Math
// URL:
// https://leetcode.com/problems/minimum-operations-to-make-elements-within-k-subarrays-equal/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===========================================================

// -----------------------------------------------------------
// Approach 1 of 2: Sort Every Window
// Time: O(n · x log x + n · k) Space: O(n · k)
// -----------------------------------------------------------
class Solution {
    public long minOperations(int[] nums, int x, int k) {
        int n = nums.length;
        // cost[s]: make the window at s equal
        long[] cost = new long[n - x + 1];
        for (int s = 0; s + x <= n; s++) {
            int[] window = Arrays.copyOfRange(nums, s, s + x);
            Arrays.sort(window);
            int median = window[x / 2];
            for (int v : window) {
                cost[s] += Math.abs(v - median);
            }
        }
        // dp[j][i]: j windows in the first i values
        long INF = Long.MAX_VALUE / 2;
        long[][] dp = new long[k + 1][n + 1];
        for (int j = 1; j <= k; j++) {
            Arrays.fill(dp[j], INF);
        }
        for (int j = 1; j <= k; j++) {
            for (int i = j * x; i <= n; i++) {
                // skip value i - 1
                long skip = dp[j][i - 1];
                // or end a window there
                long take = dp[j - 1][i - x] + cost[i - x];
                dp[j][i] = Math.min(skip, take);
            }
        }
        return dp[k][n];
    }
}

// -----------------------------------------------------------
// Approach 2 of 2: Two Sorted Halves, Then DP (optimal)
// Time: O(n log x + n · k) Space: O(n · k)
// -----------------------------------------------------------
class Solution {
    // a sorted multiset: value -> how many copies
    private void add(TreeMap<Long, Integer> half, long v) {
        half.put(v, half.getOrDefault(v, 0) + 1);
    }

    private void remove(TreeMap<Long, Integer> half, long v) {
        int left = half.get(v) - 1;
        if (left == 0) {
            half.remove(v);
        } else {
            half.put(v, left);
        }
    }

    public long minOperations(int[] nums, int x, int k) {
        int n = nums.length;
        // low: the smaller half. high: the rest
        TreeMap<Long, Integer> low = new TreeMap<>();
        TreeMap<Long, Integer> high = new TreeMap<>();
        int lowSize = 0, highSize = 0;
        long lowSum = 0, highSum = 0;
        long[] cost = new long[n - x + 1];
        for (int i = 0; i < n; i++) {
            // the new value joins a half
            long v = nums[i];
            if (lowSize == 0 || v <= low.lastKey()) {
                add(low, v);
                lowSize++;
                lowSum += v;
            } else {
                add(high, v);
                highSize++;
                highSum += v;
            }
            // the oldest value leaves
            if (i >= x) {
                long old = nums[i - x];
                if (old <= low.lastKey()) {
                    remove(low, old);
                    lowSize--;
                    lowSum -= old;
                } else {
                    remove(high, old);
                    highSize--;
                    highSum -= old;
                }
            }
            // low keeps one extra, at most
            while (lowSize > highSize + 1) {
                long top = low.lastKey();
                remove(low, top);
                lowSize--;
                lowSum -= top;
                add(high, top);
                highSize++;
                highSum += top;
            }
            while (lowSize < highSize) {
                long bottom = high.firstKey();
                remove(high, bottom);
                highSize--;
                highSum -= bottom;
                add(low, bottom);
                lowSize++;
                lowSum += bottom;
            }
            // a full window: price it
            if (i >= x - 1) {
                long median = low.lastKey();
                long below = median * lowSize - lowSum;
                long above = highSum - median * highSize;
                cost[i - x + 1] = below + above;
            }
        }
        // dp[j][i]: j windows in the first i values
        long INF = Long.MAX_VALUE / 2;
        long[][] dp = new long[k + 1][n + 1];
        for (int j = 1; j <= k; j++) {
            Arrays.fill(dp[j], INF);
        }
        for (int j = 1; j <= k; j++) {
            for (int i = j * x; i <= n; i++) {
                // skip value i - 1
                long skip = dp[j][i - 1];
                // or end a window there
                long take = dp[j - 1][i - x] + cost[i - x];
                dp[j][i] = Math.min(skip, take);
            }
        }
        return dp[k][n];
    }
}
