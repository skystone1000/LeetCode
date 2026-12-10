# ============================================================
# 4043. Count Rotations With Exactly K Equal Adjacent Pairs
# Difficulty : Easy
# Tags       : String, Counting, Math
# URL        : https://leetcode.com/problems/count-rotations-with-exactly-k-equal-adjacent-pairs/
# ============================================================
class Solution:
    def countRotations(self, s: str, k: int) -> int:
        n = len(s)
        # c = adjacent-equal pairs on the CIRCLE: index n-1 wraps back to 0.
        c = sum(1 for i in range(n) if s[i] == s[(i + 1) % n])
        # Cutting the circle deletes exactly one pair, so a rotation
        # scores c (cut an unequal pair) or c-1 (cut an equal one).
        if k == c:
            return n - c   # the n-c cuts that land on an unequal pair
        if k == c - 1:
            return c       # the c cuts that break an equal pair
        return 0           # no rotation can score anything else
