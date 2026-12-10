# =====================================================================
# 3665. Twisted Mirror Path Count
# Difficulty: Medium
# Tags: Array, Dynamic Programming, Matrix
# URL: https://leetcode.com/problems/twisted-mirror-path-count/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =====================================================================

# ---------------------------------------------------------------------
# Approach 1 of 2: Simulate Every Path
# Time: O(2^(m+n)) Space: O(m + n)
# ---------------------------------------------------------------------
class Solution:
    def uniquePaths(self, grid: List[List[int]]) -> int:
        MOD = 1000000007
        m, n = len(grid), len(grid[0])

        # follow one move, bouncing off any mirrors
        def follow(i, j, moving_right):
            while i < m and j < n and grid[i][j] == 1:
                # right turns down, down turns right
                if moving_right:
                    i += 1
                else:
                    j += 1
                moving_right = not moving_right
            # bounced off the grid: not a valid path
            if i >= m or j >= n:
                return 0
            return walk(i, j)

        # count the paths from (i, j) to the corner
        def walk(i, j):
            if i == m - 1 and j == n - 1:
                return 1
            right = follow(i, j + 1, True)
            down = follow(i + 1, j, False)
            return (right + down) % MOD

        return walk(0, 0)

# ---------------------------------------------------------------------
# Approach 2 of 2: Two Counts per Cell (optimal)
# Time: O(m * n) Space: O(m * n)
# ---------------------------------------------------------------------
class Solution:
    def uniquePaths(self, grid: List[List[int]]) -> int:
        MOD = 1000000007
        m, n = len(grid), len(grid[0])
        # from_left[i][j]: ways to reach (i, j) moving right
        from_left = [[0] * n for _ in range(m)]
        # from_top[i][j]: ways to reach (i, j) moving down
        from_top = [[0] * n for _ in range(m)]
        # the robot starts at (0, 0)
        from_left[0][0] = 1
        for i in range(m):
            for j in range(n):
                if j > 0:
                    # down-moves into the left cell go on right
                    from_left[i][j] = from_top[i][j - 1]
                    # its right-moves go on only if it has no mirror
                    if grid[i][j - 1] == 0:
                        from_left[i][j] += from_left[i][j - 1]
                    from_left[i][j] %= MOD
                if i > 0:
                    # right-moves into the cell above go on down
                    from_top[i][j] = from_left[i - 1][j]
                    # its down-moves go on only if it has no mirror
                    if grid[i - 1][j] == 0:
                        from_top[i][j] += from_top[i - 1][j]
                    from_top[i][j] %= MOD
        return (from_left[m - 1][n - 1] + from_top[m - 1][n - 1]) % MOD
