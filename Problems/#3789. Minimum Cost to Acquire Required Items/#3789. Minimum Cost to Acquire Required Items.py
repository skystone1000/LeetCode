# ==============================================================================================
# 3789. Minimum Cost to Acquire Required Items
# Difficulty: Medium
# Tags: Math, Greedy
# URL: https://leetcode.com/problems/minimum-cost-to-acquire-required-items/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE
# of them into LeetCode.
# ==============================================================================================

# ----------------------------------------------------------------------------------------------
# Approach 1 of 2: Try Every Combo Count
# Time: O(max(need1, need2)) Space: O(1)
# ----------------------------------------------------------------------------------------------
class Solution:
    def minimumCost(self, cost1: int, cost2: int, costBoth: int, need1: int, need2: int) -> int:
        best = float("inf")
        # k = how many combo items we buy
        for k in range(max(need1, need2) + 1):
            # what the combos leave uncovered
            left1 = max(0, need1 - k)
            left2 = max(0, need2 - k)
            total = k * costBoth + left1 * cost1 + left2 * cost2
            best = min(best, total)
        return best

# ----------------------------------------------------------------------------------------------
# Approach 2 of 2: Greedy Unit Prices (optimal)
# Time: O(1) Space: O(1)
# ----------------------------------------------------------------------------------------------
class Solution:
    def minimumCost(self, cost1: int, cost2: int, costBoth: int, need1: int, need2: int) -> int:
        # cheapest way to cover one unit of BOTH types
        pair_price = min(costBoth, cost1 + cost2)
        # cheapest way to cover one unit of a single type
        price1 = min(costBoth, cost1)
        price2 = min(costBoth, cost2)
        # units both needs share
        pairs = min(need1, need2)
        left1 = need1 - pairs
        left2 = need2 - pairs
        return pairs * pair_price + left1 * price1 + left2 * price2
