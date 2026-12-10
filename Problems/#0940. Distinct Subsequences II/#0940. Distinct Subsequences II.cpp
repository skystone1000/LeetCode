// ============================================================
// 940. Distinct Subsequences II
// Difficulty : Hard
// Tags       : String, Dynamic Programming
// URL        : https://leetcode.com/problems/distinct-subsequences-ii/
// ============================================================
class Solution {
public:
    int distinctSubseqII(string s) {
        const int MOD = 1e9 + 7;
        // end[c] = number of DISTINCT subsequences ending in letter c.
        long long end[26] = {0};
        for (char ch : s) {
            long long total = 1;              // ch on its own
            for (long long e : end) total = (total + e) % MOD;
            // OVERWRITE, never +=. The new value already counts every
            // string the old one did, so duplicates cancel themselves
            // and no subtraction is ever needed.
            end[ch - 'a'] = total;
        }
        long long ans = 0;
        for (long long e : end) ans = (ans + e) % MOD;
        return (int)ans;
    }
};
