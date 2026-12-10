# =======================================================
# 462. Minimum Moves to Equal Array Elements II
# Difficulty: Medium
# Tags: Array, Math, Sorting
# URL:
# https://leetcode.com/problems/minimum-moves-to-equal-array-elements-ii/
# 3 approaches, brute force -> optimal. Each block below
# is a complete class Solution: paste ONE of them into
# LeetCode.
# =======================================================

# -------------------------------------------------------
# Approach 1 of 3: Try Every Target
# Time: O(n²) Space: O(1)
# -------------------------------------------------------
class Solution:
    def minMoves2(self, nums: list[int]) -> int:
        best = float("inf")
        # try every value as the target
        for target in nums:
            cost = 0
            for x in nums:
                cost += abs(x - target)
            if cost < best:
                best = cost
        return best

# -------------------------------------------------------
# Approach 2 of 3: Sort, Then Take the Median
# Time: O(n log n) Space: O(1)
# -------------------------------------------------------
class Solution:
    def minMoves2(self, nums: list[int]) -> int:
        nums.sort()
        # the middle value is the target
        median = nums[len(nums) // 2]
        moves = 0
        for x in nums:
            moves += abs(x - median)
        return moves

# -------------------------------------------------------
# Approach 3 of 3: Quickselect the Median (optimal)
# Time: O(n) average Space: O(1)
# -------------------------------------------------------
import random


class Solution:
    def minMoves2(self, nums: list[int]) -> int:
        # the median sits at index k once sorted
        k = len(nums) // 2
        lo = 0
        hi = len(nums) - 1
        while True:
            pivot = nums[random.randint(lo, hi)]
            # split into less, equal, greater
            lt = lo
            i = lo
            gt = hi
            while i <= gt:
                if nums[i] < pivot:
                    nums[lt], nums[i] = nums[i], nums[lt]
                    lt += 1
                    i += 1
                elif nums[i] > pivot:
                    nums[gt], nums[i] = nums[i], nums[gt]
                    gt -= 1
                else:
                    i += 1
            # keep only the part holding k
            if k < lt:
                hi = lt - 1
            elif k > gt:
                lo = gt + 1
            else:
                break
        median = nums[k]
        # every value walks to it
        moves = 0
        for x in nums:
            moves += abs(x - median)
        return moves
