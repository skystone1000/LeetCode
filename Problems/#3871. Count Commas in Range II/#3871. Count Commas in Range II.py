# ============================================================
# 3871. Count Commas in Range II
# Difficulty : Medium
# Tags       : Math
# URL        : https://leetcode.com/problems/count-commas-in-range-ii/
# ============================================================
class Solution:
    def countCommas(self, n: int) -> int:
        # Do not ask how many commas each NUMBER has. Ask how many numbers
        # each COMMA POSITION covers. The k-th comma from the right exists
        # in exactly the values >= 1000**k, and [1, n] holds
        # n - 1000**k + 1 of those.
        #
        # With n up to 10**15 this loop runs at most five times, so the
        # quadrillion-iteration version of part I is never attempted.
        total = 0
        power = 1000
        while power <= n:
            total += n - power + 1
            power *= 1000
        return total
