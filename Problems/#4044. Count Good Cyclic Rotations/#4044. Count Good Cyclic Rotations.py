# ============================================================
# 4044. Count Good Cyclic Rotations
# Difficulty : Medium
# Tags       : Array, Prefix Sum, Sliding Window
# URL        : https://leetcode.com/problems/count-good-cyclic-rotations/
# ============================================================
class Solution:
    def countGoodRotations(self, nums: list[int]) -> int:
        n = len(nums)
        h = n // 2
        total = sum(nums)
        # The halves partition the array, so second = total - first.
        # "first > second" is therefore just "2 * first > total",
        # and the second half never has to be summed at all.
        w = sum(nums[:h])              # first half of rotation 0
        good = 1 if 2 * w > total else 0
        for j in range(1, n):
            # Roll: drop the element that left, add the one that entered.
            w += nums[(j + h - 1) % n] - nums[j - 1]
            if 2 * w > total:
                good += 1
        return good
