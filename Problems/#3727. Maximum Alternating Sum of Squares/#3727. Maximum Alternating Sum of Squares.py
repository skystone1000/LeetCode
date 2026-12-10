# ============================================================
# 3727. Maximum Alternating Sum of Squares
# Difficulty : Medium
# Tags       : Array, Greedy, Sorting
# URL        : https://leetcode.com/problems/maximum-alternating-sum-of-squares/
# ============================================================
class Solution:
    def maxAlternatingSum(self, nums: List[int]) -> int:
        # A square forgets its sign, so work with the squares only.
        sq = sorted(x * x for x in nums)
        # ceil(n/2) slots are added and floor(n/2) are subtracted:
        # the smallest squares take the minus slots.
        half = len(sq) // 2
        return sum(sq[half:]) - sum(sq[:half])
