# ==============================================================================
# 3500. Minimum Cost to Divide Array Into Subarrays
# Difficulty: Hard
# Tags: Array, Dynamic Programming, Prefix Sum, Li Chao Tree
# URL:
# https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/
# 4 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ==============================================================================

# ------------------------------------------------------------------------------
# Approach 1 of 4: Try Every First Cut
# Time: O(2^n) Space: O(n)
# ------------------------------------------------------------------------------
class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        sys.setrecursionlimit(5000)
        n = len(nums)
        # preNum[i]: nums[0] + ... + nums[i - 1]
        # preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = [0] * (n + 1)
        preCost = [0] * (n + 1)
        for i in range(n):
            preNum[i + 1] = preNum[i] + nums[i]
            preCost[i + 1] = preCost[i] + cost[i]
        self.n = n
        self.k = k
        self.preNum = preNum
        self.preCost = preCost
        return self.solve(0)

    # cheapest way to cut nums[i..n-1] into pieces
    def solve(self, i: int) -> int:
        n = self.n
        preNum = self.preNum
        preCost = self.preCost
        # nothing left to cut
        if i == n:
            return 0
        best = float("inf")
        # try every end j for the piece that starts at i
        for j in range(i, n):
            piece = preNum[j + 1] * (preCost[j + 1] - preCost[i])
            best = min(best, piece + self.solve(j + 1))
        # k times every cost from i to the end
        return self.k * (preCost[n] - preCost[i]) + best

# ------------------------------------------------------------------------------
# Approach 2 of 4: Remember Each Start
# Time: O(n^2) Space: O(n)
# ------------------------------------------------------------------------------
class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        sys.setrecursionlimit(5000)
        n = len(nums)
        # preNum[i]: nums[0] + ... + nums[i - 1]
        # preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = [0] * (n + 1)
        preCost = [0] * (n + 1)
        for i in range(n):
            preNum[i + 1] = preNum[i] + nums[i]
            preCost[i + 1] = preCost[i] + cost[i]
        self.n = n
        self.k = k
        self.preNum = preNum
        self.preCost = preCost
        # memo[i] is -1 until solve(i) is known
        self.memo = [-1] * (n + 1)
        return self.solve(0)

    # cheapest way to cut nums[i..n-1] into pieces
    def solve(self, i: int) -> int:
        n = self.n
        preNum = self.preNum
        preCost = self.preCost
        # nothing left to cut
        if i == n:
            return 0
        # solved already? return the stored answer
        if self.memo[i] != -1:
            return self.memo[i]
        best = float("inf")
        # try every end j for the piece that starts at i
        for j in range(i, n):
            piece = preNum[j + 1] * (preCost[j + 1] - preCost[i])
            best = min(best, piece + self.solve(j + 1))
        # k times every cost from i to the end
        # store the answer before returning it
        self.memo[i] = self.k * (preCost[n] - preCost[i]) + best
        return self.memo[i]

# ------------------------------------------------------------------------------
# Approach 3 of 4: Fill the Table
# Time: O(n^2) Space: O(n)
# ------------------------------------------------------------------------------
class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        n = len(nums)
        # preNum[i]: nums[0] + ... + nums[i - 1]
        # preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = [0] * (n + 1)
        preCost = [0] * (n + 1)
        for i in range(n):
            preNum[i + 1] = preNum[i] + nums[i]
            preCost[i + 1] = preCost[i] + cost[i]
        # dp[i]: cheapest way to cut nums[i..n-1]
        dp = [0] * (n + 1)
        # dp[i] reads dp[j + 1], so fill right to left
        for i in range(n - 1, -1, -1):
            best = float("inf")
            # try every end j for the piece that starts at i
            for j in range(i, n):
                piece = preNum[j + 1] * (preCost[j + 1] - preCost[i])
                best = min(best, piece + dp[j + 1])
            # k times every cost from i to the end
            dp[i] = k * (preCost[n] - preCost[i]) + best
        return dp[0]

# ------------------------------------------------------------------------------
# Approach 4 of 4: Keep the Lowest Lines (optimal)
# Time: O(n) Space: O(n)
# ------------------------------------------------------------------------------
class Solution:
    def minimumCost(self, nums: List[int], cost: List[int], k: int) -> int:
        n = len(nums)
        # preNum[i]: nums[0] + ... + nums[i - 1]
        # preCost[i]: cost[0] + ... + cost[i - 1]
        preNum = [0] * (n + 1)
        preCost = [0] * (n + 1)
        for i in range(n):
            preNum[i + 1] = preNum[i] + nums[i]
            preCost[i + 1] = preCost[i] + cost[i]
        # dp[i]: cheapest way to cut nums[i..n-1]
        dp = [0] * (n + 1)
        # line m: y = a[m] - preNum[m] * x
        a = [0] * (n + 1)
        a[n] = preNum[n] * preCost[n]

        # the height of line m at x
        def line_at(m: int, x: int) -> int:
            return a[m] - preNum[m] * x

        # is line m2 never the lowest, between m1 and m3?
        def useless(m1: int, m2: int, m3: int) -> bool:
            left = (a[m1] - a[m3]) * (preNum[m1] - preNum[m2])
            right = (a[m1] - a[m2]) * (preNum[m1] - preNum[m3])
            return left >= right

        # the lines that can still be the lowest
        hull = deque([n])
        for i in range(n - 1, -1, -1):
            x = preCost[i]
            # the front line lost to the next: drop it
            while len(hull) >= 2 and line_at(hull[0], x) >= line_at(hull[1], x):
                hull.popleft()
            # the front line is now the lowest at x
            dp[i] = k * (preCost[n] - preCost[i]) + line_at(hull[0], x)
            # add the line for a piece that ends just before i
            a[i] = dp[i] + preNum[i] * preCost[i]
            while len(hull) >= 2 and useless(hull[-2], hull[-1], i):
                hull.pop()
            hull.append(i)
        return dp[0]
