# =======================================================================
# 3364. Minimum Positive Sum Subarray
# Difficulty: Easy
# Tags: Array, Sliding Window, Prefix Sum
# URL: https://leetcode.com/problems/minimum-positive-sum-subarray/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =======================================================================

# -----------------------------------------------------------------------
# Approach 1 of 2: Sum Every Window
# Time: O(n³) Space: O(1)
# -----------------------------------------------------------------------
class Solution:
    def minimumSumSubarray(self, nums: List[int], l: int, r: int) -> int:
        n = len(nums)
        best = -1
        # every start and every allowed size
        for start in range(n):
            for size in range(l, r + 1):
                if start + size > n:
                    break
                # add up the window from scratch
                total = 0
                for i in range(start, start + size):
                    total += nums[i]
                if total > 0 and (best == -1 or total < best):
                    best = total
        return best

# -----------------------------------------------------------------------
# Approach 2 of 2: Sliding Window per Size (optimal)
# Time: O(n²) Space: O(1)
# -----------------------------------------------------------------------
class Solution:
    def minimumSumSubarray(self, nums: List[int], l: int, r: int) -> int:
        n = len(nums)
        best = -1
        # one sliding pass for every size
        for size in range(l, r + 1):
            total = 0
            for i in range(n):
                # the new right end joins
                total += nums[i]
                # the old left end leaves
                if i >= size:
                    total -= nums[i - size]
                # a full window, sum above zero
                if i >= size - 1 and total > 0:
                    if best == -1 or total < best:
                        best = total
        return best
