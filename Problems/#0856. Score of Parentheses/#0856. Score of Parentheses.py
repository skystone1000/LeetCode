# ============================================================
# 856. Score of Parentheses
# Difficulty : Medium
# Tags       : String, Stack, Bracket Sequences
# URL        : https://leetcode.com/problems/score-of-parentheses/
# ============================================================
class Solution:
    def scoreOfParentheses(self, s: str) -> int:
        score = 0
        depth = 0
        for i, c in enumerate(s):
            if c == "(":
                depth += 1                   # one level deeper
            else:
                depth -= 1                   # closed, so back up one level
                if s[i - 1] == "(":          # "()" sits here: a tight pair
                    score += 1 << depth      # worth 2 ** depth
        return score
