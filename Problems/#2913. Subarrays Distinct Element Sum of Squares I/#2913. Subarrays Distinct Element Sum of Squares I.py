# ==============================================
# 2913. Subarrays Distinct Element Sum of
# Squares I
# Difficulty: Easy
# Tags: Array, Hash Table, Binary Indexed Tree,
# Segment Tree
# URL:
# https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-i/
# 2 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# ==============================================

# ----------------------------------------------
# Approach 1 of 2: Rebuild a Set per Subarray
# Time: O(n³) Space: O(n)
# ----------------------------------------------
class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        n = len(nums)
        total = 0
        # every start i, then every end j
        for i in range(n):
            for j in range(i, n):
                # rebuild the set of nums[i..j]
                d = len(set(nums[i:j + 1]))
                total += d * d
        return total

# ----------------------------------------------
# Approach 2 of 2: Grow the Window From Each
# Start (optimal)
# Time: O(n²) Space: O(1)
# ----------------------------------------------
class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        n = len(nums)
        total = 0
        for i in range(n):
            # values are 1..100: 101 flags
            seen = [False] * 101
            distinct = 0
            # grow the window to the right
            for j in range(i, n):
                # a value new to this start
                if not seen[nums[j]]:
                    seen[nums[j]] = True
                    distinct += 1
                # nums[i..j] ends here
                total += distinct * distinct
        return total
