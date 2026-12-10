# ============================================================
# 3723. Maximize Sum of Squares of Digits
# Difficulty : Medium
# Tags       : Math, Greedy
# URL        : https://leetcode.com/problems/maximize-sum-of-squares-of-digits/
# ============================================================
class Solution:
    def maxSumOfSquares(self, num: int, sum: int) -> str:
        # num digits can hold at most 9 each.
        if sum > 9 * num:
            return ""
        # Pour the sum into the leftmost digits, nine at a time.
        nines, rest = divmod(sum, 9)
        ans = "9" * nines + (str(rest) if rest else "")
        return ans + "0" * (num - len(ans))
