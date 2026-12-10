# ==================================================================
# 3505. Minimum Operations to Make Elements Within K Subarrays Equal
# Difficulty: Hard
# Tags: Array, Sliding Window, Heap (Priority Queue), Dynamic
# Programming, Hash Table, Math
# URL:
# https://leetcode.com/problems/minimum-operations-to-make-elements-within-k-subarrays-equal/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ==================================================================

# ------------------------------------------------------------------
# Approach 1 of 2: Sort Every Window
# Time: O(n · x log x + n · k) Space: O(n · k)
# ------------------------------------------------------------------
class Solution:
    def minOperations(self, nums: list[int], x: int, k: int) -> int:
        n = len(nums)
        # cost[s]: make the window at s equal
        cost = [0] * (n - x + 1)
        for s in range(n - x + 1):
            window = sorted(nums[s:s + x])
            median = window[x // 2]
            for v in window:
                cost[s] += abs(v - median)
        # dp[j][i]: j windows in the first i values
        INF = float("inf")
        dp = [[INF] * (n + 1) for _ in range(k + 1)]
        for i in range(n + 1):
            dp[0][i] = 0
        for j in range(1, k + 1):
            for i in range(j * x, n + 1):
                # skip value i - 1
                skip = dp[j][i - 1]
                # or end a window there
                take = dp[j - 1][i - x] + cost[i - x]
                dp[j][i] = min(skip, take)
        return dp[k][n]

# ------------------------------------------------------------------
# Approach 2 of 2: Two Sorted Halves, Then DP (optimal)
# Time: O(n log x + n · k) Space: O(n · k)
# ------------------------------------------------------------------
from sortedcontainers import SortedList


class Solution:
    def minOperations(self, nums: list[int], x: int, k: int) -> int:
        n = len(nums)
        # low: the smaller half. high: the rest
        low = SortedList()
        high = SortedList()
        low_sum = 0
        high_sum = 0
        cost = [0] * (n - x + 1)
        for i in range(n):
            # the new value joins a half
            v = nums[i]
            if len(low) == 0 or v <= low[-1]:
                low.add(v)
                low_sum += v
            else:
                high.add(v)
                high_sum += v
            # the oldest value leaves
            if i >= x:
                old = nums[i - x]
                if old <= low[-1]:
                    low.remove(old)
                    low_sum -= old
                else:
                    high.remove(old)
                    high_sum -= old
            # low keeps one extra, at most
            while len(low) > len(high) + 1:
                top = low.pop()
                low_sum -= top
                high.add(top)
                high_sum += top
            while len(low) < len(high):
                bottom = high.pop(0)
                high_sum -= bottom
                low.add(bottom)
                low_sum += bottom
            # a full window: price it
            if i >= x - 1:
                median = low[-1]
                below = median * len(low) - low_sum
                above = high_sum - median * len(high)
                cost[i - x + 1] = below + above
        # dp[j][i]: j windows in the first i values
        INF = float("inf")
        dp = [[INF] * (n + 1) for _ in range(k + 1)]
        for i in range(n + 1):
            dp[0][i] = 0
        for j in range(1, k + 1):
            for i in range(j * x, n + 1):
                # skip value i - 1
                skip = dp[j][i - 1]
                # or end a window there
                take = dp[j - 1][i - x] + cost[i - x]
                dp[j][i] = min(skip, take)
        return dp[k][n]
