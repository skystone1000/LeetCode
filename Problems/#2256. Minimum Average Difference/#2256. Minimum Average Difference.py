# =============================================================
# 2256. Minimum Average Difference
# Difficulty: Medium
# Tags: Array, Prefix Sum
# URL:
# https://leetcode.com/problems/minimum-average-difference/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# =============================================================

# -------------------------------------------------------------
# Approach 1 of 2: Brute Force
# Time: O(n²) Space: O(1)
# -------------------------------------------------------------
class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        n = len(nums)
        best = 0
        best_diff = float("inf")
        for i in range(n):
            # add up the first i + 1 values
            left = 0
            for k in range(i + 1):
                left += nums[k]
            # add up the rest
            right = 0
            for k in range(i + 1, n):
                right += nums[k]
            left_avg = left // (i + 1)
            # an empty right side averages 0
            right_avg = 0
            if i < n - 1:
                right_avg = right // (n - i - 1)
            diff = abs(left_avg - right_avg)
            # strictly smaller keeps the first index
            if diff < best_diff:
                best_diff = diff
                best = i
        return best

# -------------------------------------------------------------
# Approach 2 of 2: Running Prefix Sum (optimal)
# Time: O(n) Space: O(1)
# -------------------------------------------------------------
class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        n = len(nums)
        # the sum of every value
        total = sum(nums)
        best = 0
        best_diff = float("inf")
        left = 0
        for i in range(n):
            # grow the left sum by one value
            left += nums[i]
            right = total - left
            left_avg = left // (i + 1)
            # an empty right side averages 0
            right_avg = 0
            if i < n - 1:
                right_avg = right // (n - i - 1)
            diff = abs(left_avg - right_avg)
            # strictly smaller keeps the first index
            if diff < best_diff:
                best_diff = diff
                best = i
        return best
