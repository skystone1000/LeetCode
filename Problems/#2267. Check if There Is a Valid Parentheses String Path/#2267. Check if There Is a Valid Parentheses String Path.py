# ============================================================
# 2267. Check if There Is a Valid Parentheses String Path
# Difficulty : Hard
# Tags       : Array, Dynamic Programming, Matrix, Bracket Sequences
# URL        : https://leetcode.com/problems/check-if-there-is-a-valid-parentheses-string-path/
# ============================================================
class Solution:
    def hasValidPath(self, grid: List[List[str]]) -> bool:
        m, n = len(grid), len(grid[0])
        # A path visits m + n - 1 cells. An odd count never balances.
        if (m + n) % 2 == 0:
            return False

        cap = (1 << ((m + n) // 2 + 1)) - 1   # balances above this never close
        up = [0] * n                          # bit k = balance k reachable
        for r in range(m):
            cur = [0] * n
            for c in range(n):
                reach = 1 if r == 0 and c == 0 else 0   # start: balance 0
                if r:
                    reach |= up[c]            # came down from above
                if c:
                    reach |= cur[c - 1]       # came right from the left
                # '(' lifts every balance, ')' drops it and zero falls off
                shifted = reach << 1 if grid[r][c] == "(" else reach >> 1
                cur[c] = shifted & cap
            up = cur
        return up[n - 1] & 1 == 1             # balance 0 at the far corner
