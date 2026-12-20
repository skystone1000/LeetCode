# ===================================================================
# 2104. Sum of Subarray Ranges
# Difficulty: Medium
# Tags: Array, Stack, Monotonic Stack
# URL: https://leetcode.com/problems/sum-of-subarray-ranges/
# 3 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ===================================================================

# -------------------------------------------------------------------
# Approach 1 of 3: Check Every Subarray
# Time: O(n³) Space: O(1)
# -------------------------------------------------------------------
class Solution:
    def subArrayRanges(self, nums: list[int]) -> int:
        n = len(nums)
        total = 0
        # every start and every end
        for start in range(n):
            for end in range(start, n):
                # scan the subarray for its extremes
                big = nums[start]
                small = nums[start]
                for k in range(start, end + 1):
                    big = max(big, nums[k])
                    small = min(small, nums[k])
                total += big - small
        return total

# -------------------------------------------------------------------
# Approach 2 of 3: Grow From Each Start
# Time: O(n²) Space: O(1)
# -------------------------------------------------------------------
class Solution:
    def subArrayRanges(self, nums: list[int]) -> int:
        n = len(nums)
        total = 0
        for start in range(n):
            big = nums[start]
            small = nums[start]
            # grow the end one step at a time
            for end in range(start, n):
                # only the new number can change them
                big = max(big, nums[end])
                small = min(small, nums[end])
                total += big - small
        return total

# -------------------------------------------------------------------
# Approach 3 of 3: Monotonic Stack Counting (optimal)
# Time: O(n) Space: O(n)
# -------------------------------------------------------------------
class Solution:
    def sumOfMaximums(self, nums: list[int]) -> int:
        n = len(nums)
        total = 0
        # indexes whose values fall from bottom to top
        stack = []
        for i in range(n + 1):
            # a bigger number, or the end, pops the top
            while stack and (i == n or nums[stack[-1]] < nums[i]):
                mid = stack.pop()
                left = -1
                if stack:
                    left = stack[-1]
                # mid is the largest in this many subarrays
                count = (mid - left) * (i - mid)
                total += nums[mid] * count
            stack.append(i)
        return total

    def subArrayRanges(self, nums: list[int]) -> int:
        # the smallest is the largest once signs flip
        flipped = []
        for x in nums:
            flipped.append(-x)
        return self.sumOfMaximums(nums) + self.sumOfMaximums(flipped)
