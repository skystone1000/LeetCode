# ============================================================
# 1614. Maximum Nesting Depth of the Parentheses
# Difficulty : Easy
# Tags       : String, Stack, Bracket Sequences
# URL        : https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/
# ============================================================
class Solution:
    def maxDepth(self, s: str) -> int:
        depth = 0                      # pairs open right now
        best = 0                       # deepest we have ever been
        for c in s:
            if c == "(":               # one more pair is live
                depth += 1
                best = max(best, depth)
            elif c == ")":             # that pair just closed
                depth -= 1
            # digits and operators sit inside a pair, they never open one
        return best
