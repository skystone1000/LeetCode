# ===================================================
# 3882. Minimum XOR Path in a Grid
# Difficulty: Medium
# Tags: Array, Dynamic Programming, Bit Manipulation,
# Matrix
# URL:
# https://leetcode.com/problems/minimum-xor-path-in-a-grid/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of
# them into LeetCode.
# ===================================================

# ---------------------------------------------------
# Approach 1 of 2: Try Every Path
# Time: O(2^(m+n)) Space: O(m + n)
# ---------------------------------------------------
class Solution:
    def minCost(self, grid: list[list[int]]) -> int:
        self.grid = grid
        self.best = float("inf")
        self.walk(0, 0, 0)
        return self.best

    # carry the XOR of the path so far
    def walk(self, i: int, j: int, acc: int) -> None:
        g = self.grid
        acc ^= g[i][j]
        m, n = len(g), len(g[0])
        # at the corner, one full path is done
        if i == m - 1 and j == n - 1:
            self.best = min(self.best, acc)
            return
        # branch: step down, then step right
        if i + 1 < m:
            self.walk(i + 1, j, acc)
        if j + 1 < n:
            self.walk(i, j + 1, acc)

# ---------------------------------------------------
# Approach 2 of 2: Reachable XOR Sets (optimal)
# Time: O(m * n * 1024) Space: O(n * 1024)
# ---------------------------------------------------
class Solution:
    def minCost(self, grid: list[list[int]]) -> int:
        n = len(grid[0])
        # prev[j]: XORs that reach the cell
        # above column j
        prev = [set() for _ in range(n)]
        # the path enters the start with XOR 0
        prev[0].add(0)
        for i in range(len(grid)):
            cur = [set() for _ in range(n)]
            for j in range(n):
                # arrive from above or from the left
                arriving = set(prev[j])
                if j > 0:
                    arriving.update(cur[j - 1])
                # then pick up this cell's value
                for x in arriving:
                    cur[j].add(x ^ grid[i][j])
            prev = cur
        # the smallest XOR that reaches the corner
        return min(prev[n - 1])
