// ==================================================================================
// 3789. Minimum Cost to Acquire Required Items
// Difficulty: Medium
// Tags: Math, Greedy
// URL: https://leetcode.com/problems/minimum-cost-to-acquire-required-items/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==================================================================================

// ----------------------------------------------------------------------------------
// Approach 1 of 2: Try Every Combo Count
// Time: O(max(need1, need2)) Space: O(1)
// ----------------------------------------------------------------------------------
class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        long long best = LLONG_MAX;
        // k = how many combo items we buy
        for (long long k = 0; k <= max(need1, need2); k++) {
            // what the combos leave uncovered
            long long left1 = max(0LL, need1 - k);
            long long left2 = max(0LL, need2 - k);
            long long total = k * costBoth + left1 * cost1 + left2 * cost2;
            best = min(best, total);
        }
        return best;
    }
};

// ----------------------------------------------------------------------------------
// Approach 2 of 2: Greedy Unit Prices (optimal)
// Time: O(1) Space: O(1)
// ----------------------------------------------------------------------------------
class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
        // cheapest way to cover one unit of BOTH types
        long long pairPrice = min(costBoth, cost1 + cost2);
        // cheapest way to cover one unit of a single type
        long long price1 = min(costBoth, cost1);
        long long price2 = min(costBoth, cost2);
        // units both needs share
        long long pairs = min(need1, need2);
        long long left1 = need1 - pairs;
        long long left2 = need2 - pairs;
        return pairs * pairPrice + left1 * price1 + left2 * price2;
    }
};

// ----------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------------------
class Solution {
public:
  long long minimumCost(int cost1, int cost2,
      int costBoth, int need1, int need2) {
    // cheapest way to cover one of EACH type
    long long pairPrice = min(costBoth, cost1 + cost2);
    // cheapest way to cover one of a single type
    long long price1 = min(costBoth, cost1);
    long long price2 = min(costBoth, cost2);
    // units both needs share
    long long pairs = min(need1, need2);
    long long left1 = need1 - pairs;
    long long left2 = need2 - pairs;
    return pairs * pairPrice
         + left1 * price1 + left2 * price2;
  }
};
