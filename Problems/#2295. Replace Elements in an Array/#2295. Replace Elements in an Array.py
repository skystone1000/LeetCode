# ===================================================================================
# 2295. Replace Elements in an Array
# Difficulty: Medium
# Tags: Array, Hash Table, Simulation
# URL: https://leetcode.com/problems/replace-elements-in-an-array/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ===================================================================================

# -----------------------------------------------------------------------------------
# Approach 1 of 2: Brute Force
# Time: O(n·m) Space: O(1)
# -----------------------------------------------------------------------------------
class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        n = len(nums)
        for op in operations:
            old_val = op[0]
            new_val = op[1]
            # scan for the old value
            for i in range(n):
                if nums[i] == old_val:
                    nums[i] = new_val
                    # values are distinct, so stop
                    break
        return nums

# -----------------------------------------------------------------------------------
# Approach 2 of 2: Value-to-Index Hash Map (optimal)
# Time: O(n + m) Space: O(n)
# -----------------------------------------------------------------------------------
class Solution:
    def arrayChange(self, nums: list[int], operations: list[list[int]]) -> list[int]:
        # where each value sits
        pos = {}
        for i in range(len(nums)):
            pos[nums[i]] = i
        for op in operations:
            old_val = op[0]
            new_val = op[1]
            # jump straight to the old value
            i = pos[old_val]
            nums[i] = new_val
            # the new value now lives there
            del pos[old_val]
            pos[new_val] = i
        return nums
