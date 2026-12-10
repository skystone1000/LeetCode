# ============================================================
# 2778. Sum of Squares of Special Elements
# Difficulty : Easy
# Tags       : Array, Enumeration
# URL        : https://leetcode.com/problems/sum-of-squares-of-special-elements/
# ============================================================
class Solution:
    def sumOfSquares(self, nums: list[int]) -> int:
        n = len(nums)
        total = 0
        i = 1
        # Divisors of n come in pairs (i, n // i), and the smaller one of
        # every pair is at most sqrt(n). So walk i only while i * i <= n.
        while i * i <= n:
            if n % i == 0:
                total += nums[i - 1] ** 2      # positions are 1-indexed
                j = n // i                     # the partner divisor
                if j != i:                     # n a perfect square: count once
                    total += nums[j - 1] ** 2
            i += 1
        return total
