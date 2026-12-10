# =================================================================================
# 3105. Longest Strictly Increasing or Strictly Decreasing Subarray
# Difficulty: Easy
# Tags: Array
# URL:
# https://leetcode.com/problems/longest-strictly-increasing-or-strictly-decreasing-subarray/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# =================================================================================

# ---------------------------------------------------------------------------------
# Approach 1 of 2: Grow From Every Start
# Time: O(n²) Space: O(1)
# ---------------------------------------------------------------------------------
class Solution:
    def longestMonotonicSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        best = 1
        # try every starting index
        for start in range(n):
            # grow a rising run from start
            up = 1
            while start + up < n and nums[start + up] > nums[start + up - 1]:
                up += 1
            # grow a falling run from start
            down = 1
            while start + down < n and nums[start + down] < nums[start + down - 1]:
                down += 1
            best = max(best, up, down)
        return best

# ---------------------------------------------------------------------------------
# Approach 2 of 2: One Pass, Two Counters (optimal)
# Time: O(n) Space: O(1)
# ---------------------------------------------------------------------------------
class Solution:
    def longestMonotonicSubarray(self, nums: List[int]) -> int:
        best = 1
        # run lengths ending at index i
        up = 1
        down = 1
        for i in range(1, len(nums)):
            if nums[i] > nums[i - 1]:
                up += 1
                down = 1
            elif nums[i] < nums[i - 1]:
                down += 1
                up = 1
            else:
                # a tie breaks both runs
                up = 1
                down = 1
            best = max(best, up, down)
        return best
