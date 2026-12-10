# ============================================================
# 1541. Minimum Insertions to Balance a Parentheses String
# Difficulty : Medium
# Tags       : String, Stack, Greedy, Bracket Sequences
# URL        : https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/
# ============================================================
class Solution:
    def minInsertions(self, s: str) -> int:
        added = 0
        owed = 0                      # closers still due
        for c in s:
            if c == "(":
                if owed % 2 == 1:     # a lone ')' is waiting for its twin
                    added += 1        # insert it now, before this opener
                    owed -= 1
                owed += 2             # this opener wants "))"
            else:
                owed -= 1             # this closer pays one
                if owed < 0:          # nothing was owed
                    added += 1        # insert a '(' in front of it
                    owed += 2         # which owes two, one already paid
        return added + owed           # settle whatever is still due
