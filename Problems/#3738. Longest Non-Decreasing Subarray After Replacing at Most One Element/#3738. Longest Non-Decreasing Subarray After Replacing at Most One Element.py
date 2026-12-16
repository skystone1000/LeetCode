# ==========================================================================
# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element
# Difficulty: Medium
# Tags: Array, Dynamic Programming
# URL:
# https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
# 4 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ==========================================================================

# --------------------------------------------------------------------------
# Approach 1 of 4: Recount Every Run
# Time: O(n^2) Space: O(n)
# --------------------------------------------------------------------------
class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        best = 0
        # try replacing each index i
        for i in range(n):
            # run ending just before i
            left = 0
            if i > 0:
                left = self.endLen(nums, i - 1)
            # run starting just after i
            right = 0
            if i < n - 1:
                right = self.startLen(nums, i + 1)
            # nums[i] joins both runs if they fit together
            if i > 0 and i < n - 1 and nums[i - 1] <= nums[i + 1]:
                best = max(best, left + 1 + right)
            else:
                best = max(best, max(left, right) + 1)
        return best

    # longest non-decreasing run ending at i
    def endLen(self, nums: List[int], i: int) -> int:
        # first element, or a drop: the run is just nums[i]
        if i == 0 or nums[i - 1] > nums[i]:
            return 1
        return self.endLen(nums, i - 1) + 1

    # longest non-decreasing run starting at i
    def startLen(self, nums: List[int], i: int) -> int:
        # last element, or a drop: the run is just nums[i]
        if i == len(nums) - 1 or nums[i] > nums[i + 1]:
            return 1
        return self.startLen(nums, i + 1) + 1

# --------------------------------------------------------------------------
# Approach 2 of 4: Remember Every Run
# Time: O(n) Space: O(n)
# --------------------------------------------------------------------------
class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        # -1 means not solved yet
        endMemo = [-1] * n
        startMemo = [-1] * n
        best = 0
        # try replacing each index i
        for i in range(n):
            # run ending just before i
            left = 0
            if i > 0:
                left = self.endLen(nums, i - 1, endMemo)
            # run starting just after i
            right = 0
            if i < n - 1:
                right = self.startLen(nums, i + 1, startMemo)
            # nums[i] joins both runs if they fit together
            if i > 0 and i < n - 1 and nums[i - 1] <= nums[i + 1]:
                best = max(best, left + 1 + right)
            else:
                best = max(best, max(left, right) + 1)
        return best

    # longest non-decreasing run ending at i
    def endLen(self, nums: List[int], i: int, memo: List[int]) -> int:
        # solved already? return the stored answer
        if memo[i] != -1:
            return memo[i]
        # first element, or a drop: the run is just nums[i]
        if i == 0 or nums[i - 1] > nums[i]:
            memo[i] = 1
        else:
            memo[i] = self.endLen(nums, i - 1, memo) + 1
        return memo[i]

    # longest non-decreasing run starting at i
    def startLen(self, nums: List[int], i: int, memo: List[int]) -> int:
        # solved already? return the stored answer
        if memo[i] != -1:
            return memo[i]
        # last element, or a drop: the run is just nums[i]
        if i == len(nums) - 1 or nums[i] > nums[i + 1]:
            memo[i] = 1
        else:
            memo[i] = self.startLen(nums, i + 1, memo) + 1
        return memo[i]

# --------------------------------------------------------------------------
# Approach 3 of 4: Prefix and Suffix Arrays
# Time: O(n) Space: O(n)
# --------------------------------------------------------------------------
class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        # pref[i]: longest non-decreasing run ending at i
        pref = [1] * n
        for i in range(1, n):
            if nums[i - 1] <= nums[i]:
                pref[i] = pref[i - 1] + 1
        # suff[i]: longest non-decreasing run starting at i
        suff = [1] * n
        for i in range(n - 2, -1, -1):
            if nums[i] <= nums[i + 1]:
                suff[i] = suff[i + 1] + 1
        best = 0
        # try replacing each index i
        for i in range(n):
            # run ending just before i
            left = 0
            if i > 0:
                left = pref[i - 1]
            # run starting just after i
            right = 0
            if i < n - 1:
                right = suff[i + 1]
            # nums[i] joins both runs if they fit together
            if i > 0 and i < n - 1 and nums[i - 1] <= nums[i + 1]:
                best = max(best, left + 1 + right)
            else:
                best = max(best, max(left, right) + 1)
        return best

# --------------------------------------------------------------------------
# Approach 4 of 4: Previous Run Length (optimal)
# Time: O(n) Space: O(1)
# --------------------------------------------------------------------------
class Solution:
    def longestSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        best = 1
        # length of the run just before the current one
        prevLen = 0
        start = 0
        while start < n:
            # grow the run while it never goes down
            end = start
            while end + 1 < n and nums[end] <= nums[end + 1]:
                end += 1
            runLen = end - start + 1
            # replace a neighbor to extend this run by one
            best = max(best, min(n, runLen + 1))
            if start > 0:
                # replace the last number of the previous run?
                fixLast = prevLen == 1 or nums[start - 2] <= nums[start]
                # or the first number of this run?
                fixFirst = runLen == 1 or nums[start - 1] <= nums[start + 1]
                # either one joins both runs into one
                if fixLast or fixFirst:
                    best = max(best, prevLen + runLen)
            prevLen = runLen
            start = end + 1
        return best
