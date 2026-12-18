// =========================================================================================
// 3500. Minimum Cost to Divide Array Into Subarrays
// Difficulty: Hard
// Tags: Array, Dynamic Programming, Prefix Sum, Li Chao Tree
// URL: https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/
// 4 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// =========================================================================================

// -----------------------------------------------------------------------------------------
// Approach 1 of 4: Try Every First Cut
// Time: O(2^n) Space: O(n)
// -----------------------------------------------------------------------------------------
class Solution {
    private int n;
    private long K;
    private long[] preNum;
    private long[] preCost;

    public long minimumCost(int[] nums, int[] cost, int k) {
        n = nums.length;
        K = k;
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = new long[n + 1];
        preCost = new long[n + 1];
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        return solve(0);
    }

    // cheapest way to cut nums[i..n-1] into pieces
    private long solve(int i) {
        // nothing left to cut
        if (i == n) {
            return 0;
        }
        long best = Long.MAX_VALUE;
        // try every end j for the piece that starts at i
        for (int j = i; j < n; j++) {
            long piece = preNum[j + 1] * (preCost[j + 1] - preCost[i]);
            best = Math.min(best, piece + solve(j + 1));
        }
        // k times every cost from i to the end
        return K * (preCost[n] - preCost[i]) + best;
    }
}

// -----------------------------------------------------------------------------------------
// Approach 2 of 4: Remember Each Start
// Time: O(n^2) Space: O(n)
// -----------------------------------------------------------------------------------------
class Solution {
    private int n;
    private long K;
    private long[] preNum;
    private long[] preCost;
    private long[] memo;

    public long minimumCost(int[] nums, int[] cost, int k) {
        n = nums.length;
        K = k;
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = new long[n + 1];
        preCost = new long[n + 1];
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        // memo[i] is -1 until solve(i) is known
        memo = new long[n + 1];
        Arrays.fill(memo, -1);
        return solve(0);
    }

    // cheapest way to cut nums[i..n-1] into pieces
    private long solve(int i) {
        // nothing left to cut
        if (i == n) {
            return 0;
        }
        // solved already? return the stored answer
        if (memo[i] != -1) {
            return memo[i];
        }
        long best = Long.MAX_VALUE;
        // try every end j for the piece that starts at i
        for (int j = i; j < n; j++) {
            long piece = preNum[j + 1] * (preCost[j + 1] - preCost[i]);
            best = Math.min(best, piece + solve(j + 1));
        }
        // k times every cost from i to the end
        // store the answer before returning it
        memo[i] = K * (preCost[n] - preCost[i]) + best;
        return memo[i];
    }
}

// -----------------------------------------------------------------------------------------
// Approach 3 of 4: Fill the Table
// Time: O(n^2) Space: O(n)
// -----------------------------------------------------------------------------------------
class Solution {
    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        long[] preNum = new long[n + 1];
        long[] preCost = new long[n + 1];
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        // dp[i]: cheapest way to cut nums[i..n-1]
        long[] dp = new long[n + 1];
        // dp[i] reads dp[j + 1], so fill right to left
        for (int i = n - 1; i >= 0; i--) {
            long best = Long.MAX_VALUE;
            // try every end j for the piece that starts at i
            for (int j = i; j < n; j++) {
                long piece = preNum[j + 1] * (preCost[j + 1] - preCost[i]);
                best = Math.min(best, piece + dp[j + 1]);
            }
            // k times every cost from i to the end
            dp[i] = (long) k * (preCost[n] - preCost[i]) + best;
        }
        return dp[0];
    }
}

// -----------------------------------------------------------------------------------------
// Approach 4 of 4: Keep the Lowest Lines (optimal)
// Time: O(n) Space: O(n)
// -----------------------------------------------------------------------------------------
class Solution {
    private long[] preNum;
    private long[] a;

    public long minimumCost(int[] nums, int[] cost, int k) {
        int n = nums.length;
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = new long[n + 1];
        long[] preCost = new long[n + 1];
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        // dp[i]: cheapest way to cut nums[i..n-1]
        long[] dp = new long[n + 1];
        // line m: y = a[m] - preNum[m] * x
        a = new long[n + 1];
        a[n] = preNum[n] * preCost[n];
        // the lines that can still be the lowest:
        // hull[head] up to hull[tail - 1], front to back
        int[] hull = new int[n + 1];
        int head = 0;
        int tail = 0;
        hull[tail] = n;
        tail++;
        for (int i = n - 1; i >= 0; i--) {
            long x = preCost[i];
            // the front line lost to the next: drop it
            while (tail - head >= 2 && lineAt(hull[head], x) >= lineAt(hull[head + 1], x)) {
                head++;
            }
            // the front line is now the lowest at x
            dp[i] = (long) k * (preCost[n] - preCost[i]) + lineAt(hull[head], x);
            // add the line for a piece that ends just before i
            a[i] = dp[i] + preNum[i] * preCost[i];
            while (tail - head >= 2 && useless(hull[tail - 2], hull[tail - 1], i)) {
                tail--;
            }
            hull[tail] = i;
            tail++;
        }
        return dp[0];
    }

    // the height of line m at x
    private long lineAt(int m, long x) {
        return a[m] - preNum[m] * x;
    }

    // is line m2 never the lowest, between m1 and m3?
    private boolean useless(int m1, int m2, int m3) {
        long left = (a[m1] - a[m3]) * (preNum[m1] - preNum[m2]);
        long right = (a[m1] - a[m2]) * (preNum[m1] - preNum[m3]);
        return left >= right;
    }
}
