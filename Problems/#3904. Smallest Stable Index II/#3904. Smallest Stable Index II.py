# ============================================================
# 3904. Smallest Stable Index II
# Difficulty : Medium
# Tags       : Array, Prefix Sum
# URL        : https://leetcode.com/problems/smallest-stable-index-ii/
# ============================================================
class Solution:
    def firstStableIndex(self, nums: List[int], k: int) -> int:
        n = len(nums)
        suf = [0] * n
        suf[-1] = nums[-1]
        for i in range(n - 2, -1, -1):
            suf[i] = min(suf[i + 1], nums[i])

        pre = float("-inf")
        for i, x in enumerate(nums):
            pre = max(pre, x)
            if pre - suf[i] <= k:
                return i
        return -1
