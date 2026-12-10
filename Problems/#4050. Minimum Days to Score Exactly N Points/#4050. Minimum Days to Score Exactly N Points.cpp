class Solution {
public:
    int minDays(int n) {
        const int INF = INT_MAX / 2;
        // dp[x] = fewest days to score exactly x, counting one
        // skip in front of every streak (removed at the end).
        vector<int> dp(n + 1, INF);
        dp[0] = 0;
        for (int L = 1; L * (L + 1) / 2 <= n; ++L) {
            int t = L * (L + 1) / 2;   // a streak of L days scores t
            int cost = L + 1;          // L earning days + 1 skip
            for (int x = t; x <= n; ++x)
                dp[x] = min(dp[x], dp[x - t] + cost);
        }
        return dp[n] - 1;              // first streak needs no skip
    }
};
