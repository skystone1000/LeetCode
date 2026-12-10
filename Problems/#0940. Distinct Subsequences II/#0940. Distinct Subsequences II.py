# ============================================================
# 940. Distinct Subsequences II
# Difficulty : Hard
# Tags       : String, Dynamic Programming
# URL        : https://leetcode.com/problems/distinct-subsequences-ii/
# ============================================================
class Solution:
    def distinctSubseqII(self, s: str) -> int:
        MOD = 10**9 + 7
        # end[c] = number of DISTINCT subsequences ending in the letter c.
        end = {}
        for ch in s:
            # Every distinct subsequence so far can be extended by ch,
            # and ch also stands alone. Assigning rather than adding is
            # the deduplication: this value already counts everything
            # the old end[ch] counted.
            end[ch] = (sum(end.values()) + 1) % MOD
        return sum(end.values()) % MOD
