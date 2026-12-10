# ============================================================
# 1658. Minimum Operations to Reduce X to Zero
# Difficulty : Medium
# Tags       : Array, Hash Table, Binary Search, Sliding Window, Prefix Sum
# URL        : https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/
# ============================================================
class Solution:
    def minOperations(self, nums: List[int], x: int) -> int:
        n = len(nums)
        # Whatever survives the removals is one contiguous middle block, and its
        # sum is forced: total - x. Fewest removed == longest kept.
        target = sum(nums) - x
        if target < 0:
            return -1          # the whole array is smaller than x
        if target == 0:
            return n           # keep nothing: every element must go
        best = -1
        window = 0
        left = 0
        for right, value in enumerate(nums):
            window += value                # widen on the right
            while window > target:         # all values positive, so shrinking helps
                window -= nums[left]
                left += 1
            if window == target:
                best = max(best, right - left + 1)
        return -1 if best < 0 else n - best
