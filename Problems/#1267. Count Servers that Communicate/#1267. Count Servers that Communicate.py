# ============================================================================
# 1267. Count Servers that Communicate
# Difficulty: Medium
# Tags: Array, Depth-First Search, Breadth-First Search, Union-Find, Matrix,
# Counting
# URL: https://leetcode.com/problems/count-servers-that-communicate/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ============================================================================

# ----------------------------------------------------------------------------
# Approach 1 of 2: Check Each Server's Row and Column
# Time: O(m * n * (m + n)) Space: O(1)
# ----------------------------------------------------------------------------
class Solution:
    def countServers(self, grid: list[list[int]]) -> int:
        m, n = len(grid), len(grid[0])
        count = 0
        for r in range(m):
            for c in range(n):
                if grid[r][c] == 0:
                    continue
                found = False
                # another server in this row?
                for k in range(n):
                    if k != c and grid[r][k] == 1:
                        found = True
                # or in this column?
                for k in range(m):
                    if k != r and grid[k][c] == 1:
                        found = True
                if found:
                    count += 1
        return count

# ----------------------------------------------------------------------------
# Approach 2 of 2: Count Each Row and Column (optimal)
# Time: O(m * n) Space: O(m + n)
# ----------------------------------------------------------------------------
class Solution:
    def countServers(self, grid: list[list[int]]) -> int:
        m, n = len(grid), len(grid[0])
        row_count = [0] * m
        col_count = [0] * n
        # first pass: servers per row and column
        for r in range(m):
            for c in range(n):
                if grid[r][c] == 1:
                    row_count[r] += 1
                    col_count[c] += 1
        count = 0
        # second pass: keep servers that are not alone
        for r in range(m):
            for c in range(n):
                if grid[r][c] == 1 and (row_count[r] > 1 or col_count[c] > 1):
                    count += 1
        return count
