// ====================================================================================
// 3789. Minimum Cost to Acquire Required Items
// Difficulty: Medium
// Tags: Math, Greedy
// URL: https://leetcode.com/problems/minimum-cost-to-acquire-required-items/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ====================================================================================

// ------------------------------------------------------------------------------------
// Approach 1 of 2: Try Every Combo Count
// Time: O(max(need1, need2)) Space: O(1)
// ------------------------------------------------------------------------------------
class Solution {
    public long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long best = Long.MAX_VALUE;
        // k = how many combo items we buy
        for (long k = 0; k <= Math.max(need1, need2); k++) {
            // what the combos leave uncovered
            long left1 = Math.max(0, need1 - k);
            long left2 = Math.max(0, need2 - k);
            long total = k * costBoth + left1 * cost1 + left2 * cost2;
            best = Math.min(best, total);
        }
        return best;
    }
}

// ------------------------------------------------------------------------------------
// Approach 2 of 2: Greedy Unit Prices (optimal)
// Time: O(1) Space: O(1)
// ------------------------------------------------------------------------------------
class Solution {
    public long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        // cheapest way to cover one unit of BOTH types
        long pairPrice = Math.min(costBoth, cost1 + cost2);
        // cheapest way to cover one unit of a single type
        long price1 = Math.min(costBoth, cost1);
        long price2 = Math.min(costBoth, cost2);
        // units both needs share
        long pairs = Math.min(need1, need2);
        long left1 = need1 - pairs;
        long left2 = need2 - pairs;
        return pairs * pairPrice + left1 * price1 + left2 * price2;
    }
}
