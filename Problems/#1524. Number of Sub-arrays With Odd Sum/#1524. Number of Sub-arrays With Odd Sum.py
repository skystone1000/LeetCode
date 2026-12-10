# ==================================================
# 1524. Number of Sub-arrays With Odd Sum
# Difficulty: Medium
# Tags: Array, Math, Dynamic Programming, Prefix Sum
# URL:
# https://leetcode.com/problems/number-of-sub-arrays-with-odd-sum/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of
# them into LeetCode.
# ==================================================

# --------------------------------------------------
# Approach 1 of 2: Check Every Subarray
# Time: O(n²) Space: O(1)
# --------------------------------------------------
class Solution:
    def numOfSubarrays(self, arr: list[int]) -> int:
        MOD = 10**9 + 7
        n = len(arr)
        count = 0
        # every start
        for start in range(n):
            total = 0
            # grow it one number at a time
            for end in range(start, n):
                total += arr[end]
                # an odd sum counts
                if total % 2 == 1:
                    count = (count + 1) % MOD
        return count

# --------------------------------------------------
# Approach 2 of 2: Count Odd and Even Prefixes
# (optimal)
# Time: O(n) Space: O(1)
# --------------------------------------------------
class Solution:
    def numOfSubarrays(self, arr: list[int]) -> int:
        MOD = 10**9 + 7
        # the empty prefix is even
        even = 1
        odd = 0
        total = 0
        count = 0
        for x in arr:
            total += x
            if total % 2 == 1:
                # odd minus even is odd
                count = (count + even) % MOD
                odd += 1
            else:
                # even minus odd is odd
                count = (count + odd) % MOD
                even += 1
        return count
