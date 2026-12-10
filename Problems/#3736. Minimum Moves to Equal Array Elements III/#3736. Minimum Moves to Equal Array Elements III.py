# =============================================
# 3736. Minimum Moves to Equal Array Elements
# III
# Difficulty: Easy
# Tags: Array, Math
# URL:
# https://leetcode.com/problems/minimum-moves-to-equal-array-elements-iii/
# 3 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# =============================================

# ---------------------------------------------
# Approach 1 of 3: Simulate the Moves
# Time: O(n · k) Space: O(1)
# ---------------------------------------------
class Solution:
    def minMoves(self, nums: list[int]) -> int:
        moves = 0
        # stop once every value is equal
        while min(nums) != max(nums):
            # raise one smallest value
            low = nums.index(min(nums))
            nums[low] += 1
            moves += 1
        return moves

# ---------------------------------------------
# Approach 2 of 3: Sort, Then Sum the Gaps
# Time: O(n log n) Space: O(1)
# ---------------------------------------------
class Solution:
    def minMoves(self, nums: list[int]) -> int:
        # the largest ends up last
        nums.sort()
        top = nums[-1]
        moves = 0
        # each value costs its gap
        for x in nums:
            moves += top - x
        return moves

# ---------------------------------------------
# Approach 3 of 3: Lift to the Largest
# (optimal)
# Time: O(n) Space: O(1)
# ---------------------------------------------
class Solution:
    def minMoves(self, nums: list[int]) -> int:
        # find the largest value
        largest = max(nums)
        moves = 0
        # raise each value to it
        for x in nums:
            moves += largest - x
        return moves
