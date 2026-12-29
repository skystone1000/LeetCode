# ===============================================================================
# 3530. Maximum Profit from Valid Topological Order in DAG
# Difficulty: Hard
# Tags: Array, Dynamic Programming, Bit Manipulation, Graph Theory, Topological
# Sort, Bitmask
# URL:
# https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/
# 3 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ===============================================================================

# -------------------------------------------------------------------------------
# Approach 1 of 3: Try Every Order
# Time: O(n · n!) Space: O(n)
# -------------------------------------------------------------------------------
class Solution:
    def maxProfit(self, n: int, edges: List[List[int]], score: List[int]) -> int:
        # need[v]: the nodes that must come before v
        self.need = [0] * n
        for u, v in edges:
            self.need[v] |= 1 << u
        self.n = n
        self.score = score
        self.full = (1 << n) - 1
        return self.solve(0)

    # best profit for the nodes not yet in mask
    def solve(self, mask: int) -> int:
        # every node is placed
        if mask == self.full:
            return 0
        # the next node takes this position
        pos = mask.bit_count() + 1
        best = 0
        for v in range(self.n):
            bit = 1 << v
            # v is free and its parents are placed
            if mask & bit == 0 and self.need[v] & mask == self.need[v]:
                gain = self.score[v] * pos + self.solve(mask | bit)
                best = max(best, gain)
        return best

# -------------------------------------------------------------------------------
# Approach 2 of 3: Remember Each Placed Set
# Time: O(n · 2^n) Space: O(2^n)
# -------------------------------------------------------------------------------
class Solution:
    def maxProfit(self, n: int, edges: List[List[int]], score: List[int]) -> int:
        # need[v]: the nodes that must come before v
        self.need = [0] * n
        for u, v in edges:
            self.need[v] |= 1 << u
        self.n = n
        self.score = score
        self.full = (1 << n) - 1
        # memo[mask] = -1 means not solved yet
        self.memo = [-1] * (1 << n)
        return self.solve(0)

    # best profit for the nodes not yet in mask
    def solve(self, mask: int) -> int:
        # every node is placed
        if mask == self.full:
            return 0
        # solved before: reuse it
        if self.memo[mask] != -1:
            return self.memo[mask]
        # the next node takes this position
        pos = mask.bit_count() + 1
        best = 0
        for v in range(self.n):
            bit = 1 << v
            # v is free and its parents are placed
            if mask & bit == 0 and self.need[v] & mask == self.need[v]:
                gain = self.score[v] * pos + self.solve(mask | bit)
                best = max(best, gain)
        self.memo[mask] = best
        return best

# -------------------------------------------------------------------------------
# Approach 3 of 3: Fill the Mask Table (optimal)
# Time: O(n · 2^n) Space: O(2^n)
# -------------------------------------------------------------------------------
class Solution:
    def maxProfit(self, n: int, edges: List[List[int]], score: List[int]) -> int:
        # need[v]: the nodes that must come before v
        need = [0] * n
        for u, v in edges:
            need[v] |= 1 << u
        size = 1 << n
        # best[mask]: top profit once mask is placed
        # -1 means no valid order reaches mask
        best = [-1] * size
        best[0] = 0
        for mask in range(size):
            if best[mask] == -1:
                continue
            # the next node takes this position
            pos = mask.bit_count() + 1
            for v in range(n):
                bit = 1 << v
                # v is free and its parents are placed
                if mask & bit == 0 and need[v] & mask == need[v]:
                    gain = best[mask] + score[v] * pos
                    best[mask | bit] = max(best[mask | bit], gain)
        return best[size - 1]
