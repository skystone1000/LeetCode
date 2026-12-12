# ===============================================
# 3732. Maximum Product of Three Elements After
# One Replacement
# Difficulty: Medium
# Tags: Array, Math, Greedy, Sorting
# URL:
# https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
# 2 approaches, brute force -> optimal. Each
# block below is a complete class Solution: paste
# ONE of them into LeetCode.
# ===============================================

# -----------------------------------------------
# Approach 1 of 2: Try Every Pair
# Time: O(n^2) Space: O(1)
# -----------------------------------------------
class Solution:
    def maxProduct(self, nums: List[int]) -> int:
        n = len(nums)
        best = 0
        # try every pair of kept values
        for i in range(n):
            for j in range(i + 1, n):
                # only the size matters
                p = abs(nums[i] * nums[j])
                best = max(best, p)
        # the third becomes 10^5 or -10^5
        return best * 100000

# -----------------------------------------------
# Approach 2 of 2: Two Largest Sizes (optimal)
# Time: O(n) Space: O(1)
# -----------------------------------------------
class Solution:
    def maxProduct(self, nums: List[int]) -> int:
        # the two largest sizes so far
        first = 0
        second = 0
        for x in nums:
            size = abs(x)
            if size > first:
                # old top moves down
                second = first
                first = size
            elif size > second:
                second = size
        # replaced value fixes sign
        return first * second * 100000
