# ====================================================
# 3963. Create Grid With Exactly One Path
# Difficulty: Easy
# Tags: Array, String, Matrix
# URL:
# https://leetcode.com/problems/create-grid-with-exactly-one-path/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of
# them into LeetCode.
# ====================================================

# ----------------------------------------------------
# Approach 1 of 2: Staircase, Like the Examples
# Time: O(m * n) Space: O(m * n)
# ----------------------------------------------------
class Solution:
    def createGrid(self, m: int, n: int) -> list[str]:
        g = [["#"] * n for _ in range(m)]
        r = c = 0
        right = True
        g[0][0] = "."
        # alternate right and down
        while r < m - 1 or c < n - 1:
            # at an edge, the other move is forced
            if (right and c < n - 1) or r == m - 1:
                c += 1
            else:
                r += 1
            right = not right
            g[r][c] = "."
        return ["".join(row) for row in g]

# ----------------------------------------------------
# Approach 2 of 2: Top Row, Then Right Column
# (optimal)
# Time: O(m * n) Space: O(m * n)
# ----------------------------------------------------
class Solution:
    def createGrid(self, m: int, n: int) -> list[str]:
        # free top row
        top = "." * n
        # others: last cell free
        rest = "#" * (n - 1) + "."
        return [top] + [rest] * (m - 1)
