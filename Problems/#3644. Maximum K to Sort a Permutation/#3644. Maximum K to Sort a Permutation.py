# =============================================================
# 3644. Maximum K to Sort a Permutation
# Difficulty: Medium
# Tags: Array, Bit Manipulation
# URL:
# https://leetcode.com/problems/maximum-k-to-sort-a-permutation/
# 3 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# =============================================================

# -------------------------------------------------------------
# Approach 1 of 3: Try Every k
# Time: O(n³) Space: O(n)
# -------------------------------------------------------------
class Solution:
    def sortPermutation(self, nums: List[int]) -> int:
        n = len(nums)
        if nums == sorted(nums):
            return 0

        def find(x):
            while parent[x] != x:
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        # try the largest k first
        for k in range(n - 1, 0, -1):
            parent = list(range(n))
            # join values a swap may connect
            for i in range(n):
                for j in range(i + 1, n):
                    if (nums[i] & nums[j]) == k:
                        parent[find(nums[i])] = find(nums[j])
            # each index must reach its value
            if all(find(i) == find(nums[i]) for i in range(n)):
                return k
        # 0 swaps with anything
        return 0

# -------------------------------------------------------------
# Approach 2 of 3: Test k on the Misplaced
# Time: O(n²) Space: O(n)
# -------------------------------------------------------------
class Solution:
    def sortPermutation(self, nums: List[int]) -> int:
        # the values that must move
        bad = [x for i, x in enumerate(nums) if x != i]
        if not bad:
            return 0
        # try the largest k first
        for k in range(len(nums) - 1, 0, -1):
            # k must fit inside each one
            if all((x & k) == k for x in bad):
                return k
        return 0

# -------------------------------------------------------------
# Approach 3 of 3: AND the Misplaced Values (optimal)
# Time: O(n) Space: O(1)
# -------------------------------------------------------------
class Solution:
    def sortPermutation(self, nums: List[int]) -> int:
        k = -1
        # AND of the misplaced values
        for i, x in enumerate(nums):
            if x != i:
                k &= x
        # nothing moved: already sorted
        return 0 if k == -1 else k
