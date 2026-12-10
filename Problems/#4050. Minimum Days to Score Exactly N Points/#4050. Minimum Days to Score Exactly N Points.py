class Solution:
    def minDays(self, n: int) -> int:
        INF = float('inf')
        # dp[x] = fewest days to score exactly x, charging one
        # skip in front of every streak (removed at the end).
        dp = [0] + [INF] * n
        L = 1
        while L * (L + 1) // 2 <= n:
            t = L * (L + 1) // 2   # a streak of L days scores t
            cost = L + 1           # L earning days + 1 skip
            for x in range(t, n + 1):
                v = dp[x - t] + cost
                if v < dp[x]:
                    dp[x] = v
            L += 1
        return dp[n] - 1           # first streak needs no skip
