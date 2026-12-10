# ============================================================
# 3903. Smallest Stable Index I
# Difficulty : Easy
# Tags       : Array, Prefix Sum
# URL        : https://leetcode.com/problems/smallest-stable-index-i/
# ============================================================
class Solution:
    def firstStableIndex(self, nums: list[int], k: int) -> int:
        n = len(nums)
        # Backward pass: suf[i] = the minimum of nums[i..n-1].
        suf = [0] * n
        suf[n - 1] = nums[n - 1]
        for i in range(n - 2, -1, -1):
            suf[i] = min(nums[i], suf[i + 1])
        # Forward pass: carry the running max of nums[0..i].
        # Both halves of the score are now O(1) to read.
        mx = nums[0]
        for i in range(n):
            mx = max(mx, nums[i])
            if mx - suf[i] <= k:
                return i
        return -1
