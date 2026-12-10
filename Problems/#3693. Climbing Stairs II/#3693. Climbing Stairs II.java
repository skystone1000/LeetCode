// ==============================================================
// 3693. Climbing Stairs II
// Difficulty: Medium
// Tags: Array, Dynamic Programming
// URL: https://leetcode.com/problems/climbing-stairs-ii/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==============================================================

// --------------------------------------------------------------
// Approach 1 of 2: Try Every Path
// Time: O(3^n) Space: O(n)
// --------------------------------------------------------------
class Solution {
    public int climbStairs(int n, int[] costs) {
        return cheapest(0, n, costs);
    }

    // cheapest cost to climb from step i to step n
    private int cheapest(int i, int n, int[] costs) {
        // already at the top
        if (i == n) {
            return 0;
        }
        int best = Integer.MAX_VALUE;
        // try a jump of 1, 2 or 3 steps
        for (int jump = 1; jump <= 3 && i + jump <= n; jump++) {
            int j = i + jump;
            int price = costs[j - 1] + jump * jump;
            best = Math.min(best, price + cheapest(j, n, costs));
        }
        return best;
    }
}

// --------------------------------------------------------------
// Approach 2 of 2: Bottom-Up DP (optimal)
// Time: O(n) Space: O(n)
// --------------------------------------------------------------
class Solution {
    public int climbStairs(int n, int[] costs) {
        // dp[j] = cheapest cost to reach step j
        int[] dp = new int[n + 1];
        // every step starts out unreachable
        Arrays.fill(dp, Integer.MAX_VALUE);
        // we start on step 0 for free
        dp[0] = 0;
        for (int j = 1; j <= n; j++) {
            // arrive from 1, 2 or 3 steps below
            for (int jump = 1; jump <= 3 && jump <= j; jump++) {
                int i = j - jump;
                int total = dp[i] + costs[j - 1] + jump * jump;
                dp[j] = Math.min(dp[j], total);
            }
        }
        return dp[n];
    }
}
