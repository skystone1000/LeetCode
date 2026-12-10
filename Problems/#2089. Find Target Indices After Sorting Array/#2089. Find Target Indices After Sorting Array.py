# =====================================================================
# 2089. Find Target Indices After Sorting Array
# Difficulty: Easy
# Tags: Array, Binary Search, Sorting
# URL:
# https://leetcode.com/problems/find-target-indices-after-sorting-array/
# 3 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =====================================================================

# ---------------------------------------------------------------------
# Approach 1 of 3: Sort and Scan
# Time: O(n log n) Space: O(1)
# ---------------------------------------------------------------------
class Solution:
    def targetIndices(self, nums: list[int], target: int) -> list[int]:
        # sort first, as the statement says
        nums.sort()
        ans = []
        # keep every index holding target
        for i, v in enumerate(nums):
            if v == target:
                ans.append(i)
        return ans

# ---------------------------------------------------------------------
# Approach 2 of 3: Sort, Then Binary Search
# Time: O(n log n) Space: O(1)
# ---------------------------------------------------------------------
class Solution:
    def targetIndices(self, nums: list[int], target: int) -> list[int]:
        nums.sort()

        def first_at_least(x: int) -> int:
            lo, hi = 0, len(nums)
            # shrink until lo is the first fit
            while lo < hi:
                mid = (lo + hi) // 2
                if nums[mid] >= x:
                    hi = mid
                else:
                    lo = mid + 1
            return lo

        # first target, then first value past it
        lo = first_at_least(target)
        hi = first_at_least(target + 1)
        # the block between them is the answer
        return list(range(lo, hi))

# ---------------------------------------------------------------------
# Approach 3 of 3: Count, Don't Sort (optimal)
# Time: O(n) Space: O(1)
# ---------------------------------------------------------------------
class Solution:
    def targetIndices(self, nums: list[int], target: int) -> list[int]:
        less = equal = 0
        # one pass, no sort
        for x in nums:
            if x < target:
                less += 1
            elif x == target:
                equal += 1
        # targets sit right after the smaller ones
        return list(range(less, less + equal))
