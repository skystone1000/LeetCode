// ============================================================
// 940. Distinct Subsequences II
// Difficulty : Hard
// Tags       : String, Dynamic Programming
// URL        : https://leetcode.com/problems/distinct-subsequences-ii/
// ============================================================
class Solution {
    public int distinctSubseqII(String s) {
        final int MOD = 1_000_000_007;
        // end[c] = number of DISTINCT subsequences ending in letter c.
        long[] end = new long[26];
        for (char ch : s.toCharArray()) {
            long total = 1;                   // ch on its own
            for (long e : end) total = (total + e) % MOD;
            // Overwrite, never +=. The new value already counts every
            // string the old one did, so duplicates cancel themselves.
            end[ch - 'a'] = total;
        }
        long ans = 0;
        for (long e : end) ans = (ans + e) % MOD;
        return (int) ans;
    }
}
