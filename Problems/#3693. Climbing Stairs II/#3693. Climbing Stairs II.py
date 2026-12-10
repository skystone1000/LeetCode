# ==============================================================
# 3693. Climbing Stairs II
# Difficulty: Medium
# Tags: Array, Dynamic Programming
# URL: https://leetcode.com/problems/climbing-stairs-ii/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ==============================================================

# --------------------------------------------------------------
# Approach 1 of 2: Try Every Path
# Time: O(3^n) Space: O(n)
# --------------------------------------------------------------
class Solution:
    def climbStairs(self, n: int, costs: list[int]) -> int:
        return self.cheapest(0, n, costs)

    # cheapest cost to climb from step i to step n
    def cheapest(self, i: int, n: int, costs: list[int]) -> int:
        # already at the top
        if i == n:
            return 0
        best = float("inf")
        # try a jump of 1, 2 or 3 steps
        for jump in range(1, 4):
            j = i + jump
            if j > n:
                break
            price = costs[j - 1] + jump * jump
            best = min(best, price + self.cheapest(j, n, costs))
        return best

# --------------------------------------------------------------
# Approach 2 of 2: Bottom-Up DP (optimal)
# Time: O(n) Space: O(n)
# --------------------------------------------------------------
class Solution:
    def climbStairs(self, n: int, costs: list[int]) -> int:
        # dp[j] = cheapest cost to reach step j
        dp = [float("inf")] * (n + 1)
        # we start on step 0 for free
        dp[0] = 0
        for j in range(1, n + 1):
            # arrive from 1, 2 or 3 steps below
            for jump in range(1, 4):
                i = j - jump
                if i < 0:
                    break
                total = dp[i] + costs[j - 1] + jump * jump
                dp[j] = min(dp[j], total)
        return dp[n]
