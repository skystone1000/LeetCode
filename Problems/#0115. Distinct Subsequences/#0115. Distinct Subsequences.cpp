// ============================================================
// 115. Distinct Subsequences
// Difficulty : Hard
// Tags       : String, Dynamic Programming
// URL        : https://leetcode.com/problems/distinct-subsequences/
// ============================================================
class Solution {
public:
    int numDistinct(string s, string t) {
        int m = t.size();
        // dp[j] = ways to build t[0..j-1] from the part of s seen so far.
        // Intermediate counts can exceed 32 bits. Unsigned arithmetic is
        // exact mod 2^64, every step is an addition, and the answer is
        // guaranteed to fit an int — so the low bits are the true answer.
        vector<unsigned long long> dp(m + 1, 0);
        dp[0] = 1;                  // empty target: one way, pick nothing
        for (char ch : s)
            // Backwards: dp[j] reads dp[j-1] from BEFORE this character.
            for (int j = m; j >= 1; --j)
                if (t[j - 1] == ch) dp[j] += dp[j - 1];
        return (int)dp[m];
    }
};
