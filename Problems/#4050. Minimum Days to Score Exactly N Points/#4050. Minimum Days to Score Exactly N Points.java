class Solution {
    public int minDays(int n) {
        final int INF = Integer.MAX_VALUE / 2;
        // dp[x] = fewest days to score exactly x, charging one
        // skip in front of every streak (removed at the end).
        int[] dp = new int[n + 1];
        Arrays.fill(dp, INF);
        dp[0] = 0;
        for (int L = 1; L * (L + 1) / 2 <= n; L++) {
            int t = L * (L + 1) / 2;   // a streak of L days scores t
            int cost = L + 1;          // L earning days + 1 skip
            for (int x = t; x <= n; x++)
                dp[x] = Math.min(dp[x], dp[x - t] + cost);
        }
        return dp[n] - 1;              // first streak needs no skip
    }
}
