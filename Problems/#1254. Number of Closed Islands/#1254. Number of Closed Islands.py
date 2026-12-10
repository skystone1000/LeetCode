# =============================================================================
# 1254. Number of Closed Islands
# Difficulty: Medium
# Tags: Array, Depth-First Search, Breadth-First Search, Union-Find, Matrix
# URL: https://leetcode.com/problems/number-of-closed-islands/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# =============================================================================

# -----------------------------------------------------------------------------
# Approach 1 of 2: Explore Each Island
# Time: O(m * n) Space: O(m * n)
# -----------------------------------------------------------------------------
class Solution:
    def closedIsland(self, grid: list[list[int]]) -> int:
        m, n = len(grid), len(grid[0])
        seen = [[False] * n for _ in range(m)]

        # explore one island; False if it leaks
        def closed(r, c):
            sealed = True
            seen[r][c] = True
            stack = [(r, c)]
            while stack:
                r, c = stack.pop()
                for nr, nc in ((r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)):
                    # stepping off the grid is a leak
                    if not (0 <= nr < m and 0 <= nc < n):
                        sealed = False
                    elif grid[nr][nc] == 0 and not seen[nr][nc]:
                        seen[nr][nc] = True
                        stack.append((nr, nc))
            return sealed

        count = 0
        for r in range(m):
            for c in range(n):
                # a new island: count it if sealed
                if grid[r][c] == 0 and not seen[r][c] and closed(r, c):
                    count += 1
        return count

# -----------------------------------------------------------------------------
# Approach 2 of 2: Sink the Border, Then Count (optimal)
# Time: O(m * n) Space: O(m * n)
# -----------------------------------------------------------------------------
class Solution:
    def closedIsland(self, grid: list[list[int]]) -> int:
        m, n = len(grid), len(grid[0])

        # turn this land, and all land joined to it, into water
        def sink(r, c):
            stack = [(r, c)]
            while stack:
                r, c = stack.pop()
                if 0 <= r < m and 0 <= c < n and grid[r][c] == 0:
                    grid[r][c] = 1
                    stack += [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)]

        # land on the edge can never be closed
        for r in range(m):
            for c in range(n):
                if r in (0, m - 1) or c in (0, n - 1):
                    sink(r, c)
        count = 0
        # every island left is closed
        for r in range(1, m - 1):
            for c in range(1, n - 1):
                if grid[r][c] == 0:
                    count += 1
                    sink(r, c)
        return count
