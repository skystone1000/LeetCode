# ==================================================================
# 3411. Maximum Subarray With Equal Products
# Difficulty: Easy
# Tags: Array, Math, Sliding Window, Enumeration, Number Theory
# URL:
# https://leetcode.com/problems/maximum-subarray-with-equal-products/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ==================================================================

# ------------------------------------------------------------------
# Approach 1 of 2: Check Every Subarray
# Time: O(n²) Space: O(1)
# ------------------------------------------------------------------
class Solution:
    def maxLength(self, nums: List[int]) -> int:
        n = len(nums)
        best = 0
        # try every start i
        for i in range(n):
            prod = 1
            cur_gcd = 0
            cur_lcm = 1
            # grow the subarray to end at j
            for j in range(i, n):
                prod *= nums[j]
                cur_gcd = gcd(cur_gcd, nums[j])
                cur_lcm = cur_lcm // gcd(cur_lcm, nums[j]) * nums[j]
                # lcm times gcd is at most 25200
                if prod > 25200:
                    break
                if prod == cur_lcm * cur_gcd:
                    best = max(best, j - i + 1)
        return best

# ------------------------------------------------------------------
# Approach 2 of 2: Coprime Sliding Window (optimal)
# Time: O(n) Space: O(1)
# ------------------------------------------------------------------
class Solution:
    def maxLength(self, nums: List[int]) -> int:
        primes = [2, 3, 5, 7]
        # last index where each prime showed up
        last = [-1, -1, -1, -1]
        # any two numbers always pass
        best = 2
        left = 0
        for right in range(len(nums)):
            for k in range(4):
                if nums[right] % primes[k] == 0:
                    # start after the old use
                    left = max(left, last[k] + 1)
                    last[k] = right
            best = max(best, right - left + 1)
        return best
