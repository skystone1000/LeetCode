# ============================================================
# 678. Valid Parenthesis String
# Difficulty : Medium
# Tags       : String, Dynamic Programming, Stack, Greedy, Bracket Sequences
# URL        : https://leetcode.com/problems/valid-parenthesis-string/
# ============================================================
class Solution:
    def checkValidString(self, s: str) -> bool:
        lo = hi = 0                       # fewest / most brackets still open
        for c in s:
            if c == "(":
                lo, hi = lo + 1, hi + 1
            elif c == ")":
                lo, hi = lo - 1, hi - 1
            else:                         # a star is a closer, an opener, or nothing
                lo, hi = lo - 1, hi + 1
            if hi < 0:                    # more closers than anything could open
                return False
            lo = max(lo, 0)               # you cannot owe a negative opener
        return lo == 0                    # zero is reachable, so some reading balances
