# =====================================================================
# 3872. Longest Arithmetic Sequence After Changing At Most One Element
# Difficulty: Medium
# Tags: Array, Enumeration
# URL:
# https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =====================================================================

# ---------------------------------------------------------------------
# Approach 1 of 2: Try Every Replacement
# Time: O(n^2) Space: O(1)
# ---------------------------------------------------------------------
class Solution:
    def longestArithmetic(self, nums: List[int]) -> int:
        n = len(nums)
        best = 0
        # try replacing each index i
        for i in range(n):
            original = nums[i]
            # values worth trying at i
            candidates = [original]
            # keep the step on the left going
            if i >= 2:
                candidates.append(2 * nums[i - 1] - nums[i - 2])
            # keep the step on the right going
            if i + 2 < n:
                candidates.append(2 * nums[i + 1] - nums[i + 2])
            # sit halfway between both neighbors
            if i > 0 and i < n - 1:
                total = nums[i - 1] + nums[i + 1]
                if total % 2 == 0:
                    candidates.append(total // 2)
            # rescan the whole array for each value
            for value in candidates:
                nums[i] = value
                best = max(best, self.longestRun(nums))
            nums[i] = original
        return best

    # longest arithmetic subarray as it stands
    def longestRun(self, nums: List[int]) -> int:
        best = 2
        length = 2
        for j in range(2, len(nums)):
            # same step as before? the run grows
            if nums[j] - nums[j - 1] == nums[j - 1] - nums[j - 2]:
                length += 1
            else:
                length = 2
            best = max(best, length)
        return best

# ---------------------------------------------------------------------
# Approach 2 of 2: Left and Right Runs (optimal)
# Time: O(n) Space: O(n)
# ---------------------------------------------------------------------
class Solution:
    def longestArithmetic(self, nums: List[int]) -> int:
        n = len(nums)
        # left[i]: longest run ending at i
        left = [2] * n
        left[0] = 1
        for i in range(2, n):
            if nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]:
                left[i] = left[i - 1] + 1
        # right[i]: longest run starting at i
        right = [2] * n
        right[n - 1] = 1
        for i in range(n - 3, -1, -1):
            if nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]:
                right[i] = right[i + 1] + 1
        best = 0
        # try replacing each index i
        for i in range(n):
            # nums[i] sticks to the run on its left
            if i > 0:
                best = max(best, left[i - 1] + 1)
            # or to the run on its right
            if i < n - 1:
                best = max(best, right[i + 1] + 1)
            # or sits halfway between its neighbors
            if i > 0 and i < n - 1:
                gap = nums[i + 1] - nums[i - 1]
                if gap % 2 == 0:
                    step = gap // 2
                    # whole left run if its step matches
                    leftLen = 1
                    if i >= 2 and nums[i - 1] - nums[i - 2] == step:
                        leftLen = left[i - 1]
                    # whole right run if its step matches
                    rightLen = 1
                    if i + 2 < n and nums[i + 2] - nums[i + 1] == step:
                        rightLen = right[i + 1]
                    best = max(best, leftLen + 1 + rightLen)
        return best
