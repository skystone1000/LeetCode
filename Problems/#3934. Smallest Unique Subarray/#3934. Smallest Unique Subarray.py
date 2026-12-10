# ============================================================
# 3934. Smallest Unique Subarray
# Difficulty: Hard
# Tags: Array, Hash Table, Binary Search, Rolling Hash, Suffix
# Array, Hash Function
# URL: https://leetcode.com/problems/smallest-unique-subarray/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ============================================================

# ------------------------------------------------------------
# Approach 1 of 2: Count Every Length
# Time: O(n³) Space: O(n²)
# ------------------------------------------------------------
class Solution:
    def smallestUniqueSubarray(self, nums: List[int]) -> int:
        n = len(nums)
        # try every length, shortest first
        for length in range(1, n + 1):
            count = {}
            # count every subarray of this length
            for i in range(n - length + 1):
                key = tuple(nums[i:i + length])
                count[key] = count.get(key, 0) + 1
            # one seen exactly once is unique
            for seen in count.values():
                if seen == 1:
                    return length
        return n

# ------------------------------------------------------------
# Approach 2 of 2: Binary Search on Length (optimal)
# Time: O(n log n) Space: O(n)
# ------------------------------------------------------------
class Solution:
    def smallestUniqueSubarray(self, nums: List[int]) -> int:
        lo = 1
        hi = len(nums)
        while lo < hi:
            mid = (lo + hi) // 2
            if self.hasUnique(nums, mid):
                # mid works, so try shorter
                hi = mid
            else:
                lo = mid + 1
        return lo

    def hasUnique(self, nums: List[int], length: int) -> bool:
        base = 100007
        mod = 10000000000037
        # base to the power length
        power = 1
        for _ in range(length):
            power = power * base % mod
        count = {}
        h = 0
        for i in range(len(nums)):
            # add nums[i] on the right
            h = (h * base + nums[i]) % mod
            if i >= length:
                # drop the number that left
                h = (h - nums[i - length] * power) % mod
            if i >= length - 1:
                count[h] = count.get(h, 0) + 1
        # a hash seen once is a unique window
        for seen in count.values():
            if seen == 1:
                return True
        return False
