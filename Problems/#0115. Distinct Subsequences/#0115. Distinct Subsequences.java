// ============================================================
// 115. Distinct Subsequences
// Difficulty : Hard
// Tags       : String, Dynamic Programming
// URL        : https://leetcode.com/problems/distinct-subsequences/
// ============================================================
class Solution {
    public int numDistinct(String s, String t) {
        int m = t.length();
        // dp[j] = ways to build t[0..j-1] from the part of s seen so far.
        // Intermediate counts can exceed 32 bits; long wraps predictably
        // and the answer is guaranteed to fit an int, so this is exact.
        long[] dp = new long[m + 1];
        dp[0] = 1;                  // empty target: one way, pick nothing
        for (char ch : s.toCharArray())
            // Backwards: dp[j] reads dp[j-1] from BEFORE this character.
            for (int j = m; j >= 1; j--)
                if (t.charAt(j - 1) == ch) dp[j] += dp[j - 1];
        return (int) dp[m];
    }
}
