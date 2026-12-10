# ===========================================================================
# 3619. Count Islands With Total Value Divisible by K
# Difficulty: Medium
# Tags: Array, Depth-First Search, Breadth-First Search, Union-Find, Matrix
# URL:
# https://leetcode.com/problems/count-islands-with-total-value-divisible-by-k/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ===========================================================================

# ---------------------------------------------------------------------------
# Approach 1 of 2: Union-Find, Then Sum Each Root
# Time: O(m * n · log(m * n)) Space: O(m * n)
# ---------------------------------------------------------------------------
class Solution:
    def countIslands(self, grid: List[List[int]], k: int) -> int:
        m, n = len(grid), len(grid[0])
        parent = list(range(m * n))

        # follow parents up to the root
        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        # join each land cell to land on its right and below
        for r in range(m):
            for c in range(n):
                if grid[r][c] == 0:
                    continue
                cell = r * n + c
                if c + 1 < n and grid[r][c + 1] > 0:
                    parent[find(cell)] = find(cell + 1)
                if r + 1 < m and grid[r + 1][c] > 0:
                    parent[find(cell)] = find(cell + n)
        # add every land cell to its root
        total = defaultdict(int)
        for r in range(m):
            for c in range(n):
                if grid[r][c] > 0:
                    total[find(r * n + c)] += grid[r][c]
        # one root per island: test its total
        return sum(1 for t in total.values() if t % k == 0)

# ---------------------------------------------------------------------------
# Approach 2 of 2: Flood Fill and Sum Each Island (optimal)
# Time: O(m * n) Space: O(m * n)
# ---------------------------------------------------------------------------
class Solution:
    def countIslands(self, grid: List[List[int]], k: int) -> int:
        m, n = len(grid), len(grid[0])

        # sum this island, sinking each cell as it is added
        def sink(r, c):
            total = 0
            stack = [(r, c)]
            while stack:
                r, c = stack.pop()
                if 0 <= r < m and 0 <= c < n and grid[r][c] > 0:
                    total += grid[r][c]
                    grid[r][c] = 0
                    stack += [(r + 1, c), (r - 1, c), (r, c + 1), (r, c - 1)]
            return total

        count = 0
        for r in range(m):
            for c in range(n):
                # new land starts an island: test its total
                if grid[r][c] > 0 and sink(r, c) % k == 0:
                    count += 1
        return count
