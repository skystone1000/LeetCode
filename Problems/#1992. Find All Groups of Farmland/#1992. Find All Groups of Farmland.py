# ===========================================================================
# 1992. Find All Groups of Farmland
# Difficulty: Medium
# Tags: Array, Depth-First Search, Breadth-First Search, Matrix
# URL: https://leetcode.com/problems/find-all-groups-of-farmland/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ===========================================================================

# ---------------------------------------------------------------------------
# Approach 1 of 2: Flood Fill Each Group
# Time: O(m·n) Space: O(m·n)
# ---------------------------------------------------------------------------
class Solution:
    def findFarmland(self, land: list[list[int]]) -> list[list[int]]:
        m, n = len(land), len(land[0])
        groups = []
        steps = [(1, 0), (-1, 0), (0, 1), (0, -1)]
        for r in range(m):
            for c in range(n):
                if land[r][c] != 1:
                    continue
                # the first cell we meet is the top-left corner
                bottom, right = r, c
                land[r][c] = 0
                stack = [(r, c)]
                # flood the whole group, marking each cell 0
                while stack:
                    x, y = stack.pop()
                    bottom = max(bottom, x)
                    right = max(right, y)
                    for dx, dy in steps:
                        nx, ny = x + dx, y + dy
                        if 0 <= nx < m and 0 <= ny < n and land[nx][ny] == 1:
                            land[nx][ny] = 0
                            stack.append((nx, ny))
                groups.append([r, c, bottom, right])
        return groups

# ---------------------------------------------------------------------------
# Approach 2 of 2: Walk From Each Top-Left Corner (optimal)
# Time: O(m·n) Space: O(1)
# ---------------------------------------------------------------------------
class Solution:
    def findFarmland(self, land: list[list[int]]) -> list[list[int]]:
        m, n = len(land), len(land[0])
        groups = []
        for r in range(m):
            for c in range(n):
                if land[r][c] != 1:
                    continue
                # farmland above or to the left: not a corner
                if r > 0 and land[r - 1][c] == 1:
                    continue
                if c > 0 and land[r][c - 1] == 1:
                    continue
                # walk down, then right, to the far corner
                bottom = r
                while bottom + 1 < m and land[bottom + 1][c] == 1:
                    bottom += 1
                right = c
                while right + 1 < n and land[r][right + 1] == 1:
                    right += 1
                groups.append([r, c, bottom, right])
        return groups
