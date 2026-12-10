# =============================================
# 453. Minimum Moves to Equal Array Elements
# Difficulty: Medium
# Tags: Array, Math
# URL:
# https://leetcode.com/problems/minimum-moves-to-equal-array-elements/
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
            # leave one largest value alone
            top = nums.index(max(nums))
            for i in range(len(nums)):
                if i != top:
                    nums[i] += 1
            moves += 1
        return moves

# ---------------------------------------------
# Approach 2 of 3: Sort, Then Sum the Gaps
# Time: O(n log n) Space: O(1)
# ---------------------------------------------
class Solution:
    def minMoves(self, nums: list[int]) -> int:
        # nums[0] becomes the smallest
        nums.sort()
        moves = 0
        # each value costs its gap
        for i in range(1, len(nums)):
            moves += nums[i] - nums[0]
        return moves

# ---------------------------------------------
# Approach 3 of 3: Flip the Move (optimal)
# Time: O(n) Space: O(1)
# ---------------------------------------------
class Solution:
    def minMoves(self, nums: list[int]) -> int:
        # find the smallest value
        smallest = min(nums)
        moves = 0
        # lower each value to it
        for x in nums:
            moves += x - smallest
        return moves
