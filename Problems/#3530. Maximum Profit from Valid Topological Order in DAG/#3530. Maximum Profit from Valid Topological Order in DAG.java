// =====================================================================
// 3530. Maximum Profit from Valid Topological Order in DAG
// Difficulty: Hard
// Tags: Array, Dynamic Programming, Bit Manipulation, Graph Theory,
// Topological Sort, Bitmask
// URL:
// https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/
// 3 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =====================================================================

// ---------------------------------------------------------------------
// Approach 1 of 3: Try Every Order
// Time: O(n · n!) Space: O(n)
// ---------------------------------------------------------------------
class Solution {
    private int n;
    private int full;
    private int[] need;
    private int[] score;

    public int maxProfit(int n, int[][] edges, int[] score) {
        // need[v]: the nodes that must come before v
        need = new int[n];
        for (int[] e : edges) {
            need[e[1]] |= 1 << e[0];
        }
        this.n = n;
        this.score = score;
        full = (1 << n) - 1;
        return solve(0);
    }

    // best profit for the nodes not yet in mask
    private int solve(int mask) {
        // every node is placed
        if (mask == full) {
            return 0;
        }
        // the next node takes this position
        int pos = Integer.bitCount(mask) + 1;
        int best = 0;
        for (int v = 0; v < n; v++) {
            int bit = 1 << v;
            // v is free and its parents are placed
            if ((mask & bit) == 0 && (need[v] & mask) == need[v]) {
                int gain = score[v] * pos + solve(mask | bit);
                best = Math.max(best, gain);
            }
        }
        return best;
    }
}

// ---------------------------------------------------------------------
// Approach 2 of 3: Remember Each Placed Set
// Time: O(n · 2^n) Space: O(2^n)
// ---------------------------------------------------------------------
class Solution {
    private int n;
    private int full;
    private int[] need;
    private int[] score;
    private int[] memo;

    public int maxProfit(int n, int[][] edges, int[] score) {
        // need[v]: the nodes that must come before v
        need = new int[n];
        for (int[] e : edges) {
            need[e[1]] |= 1 << e[0];
        }
        this.n = n;
        this.score = score;
        full = (1 << n) - 1;
        // memo[mask] = -1 means not solved yet
        memo = new int[1 << n];
        Arrays.fill(memo, -1);
        return solve(0);
    }

    // best profit for the nodes not yet in mask
    private int solve(int mask) {
        // every node is placed
        if (mask == full) {
            return 0;
        }
        // solved before: reuse it
        if (memo[mask] != -1) {
            return memo[mask];
        }
        // the next node takes this position
        int pos = Integer.bitCount(mask) + 1;
        int best = 0;
        for (int v = 0; v < n; v++) {
            int bit = 1 << v;
            // v is free and its parents are placed
            if ((mask & bit) == 0 && (need[v] & mask) == need[v]) {
                int gain = score[v] * pos + solve(mask | bit);
                best = Math.max(best, gain);
            }
        }
        memo[mask] = best;
        return best;
    }
}

// ---------------------------------------------------------------------
// Approach 3 of 3: Fill the Mask Table (optimal)
// Time: O(n · 2^n) Space: O(2^n)
// ---------------------------------------------------------------------
class Solution {
    public int maxProfit(int n, int[][] edges, int[] score) {
        // need[v]: the nodes that must come before v
        int[] need = new int[n];
        for (int[] e : edges) {
            need[e[1]] |= 1 << e[0];
        }
        int size = 1 << n;
        // best[mask]: top profit once mask is placed
        // -1 means no valid order reaches mask
        int[] best = new int[size];
        Arrays.fill(best, -1);
        best[0] = 0;
        for (int mask = 0; mask < size; mask++) {
            if (best[mask] == -1) {
                continue;
            }
            // the next node takes this position
            int pos = Integer.bitCount(mask) + 1;
            for (int v = 0; v < n; v++) {
                int bit = 1 << v;
                // v is free and its parents are placed
                if ((mask & bit) == 0 && (need[v] & mask) == need[v]) {
                    int gain = best[mask] + score[v] * pos;
                    best[mask | bit] = Math.max(best[mask | bit], gain);
                }
            }
        }
        return best[size - 1];
    }
}
