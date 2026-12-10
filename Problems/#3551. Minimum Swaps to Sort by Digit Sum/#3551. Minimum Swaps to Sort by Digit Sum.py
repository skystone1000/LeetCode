# =====================================================================
# 3551. Minimum Swaps to Sort by Digit Sum
# Difficulty: Medium
# Tags: Array, Hash Table, Sorting
# URL:
# https://leetcode.com/problems/minimum-swaps-to-sort-by-digit-sum/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =====================================================================

# ---------------------------------------------------------------------
# Approach 1 of 2: Swap Each Slot Into Place
# Time: O(n²) Space: O(n)
# ---------------------------------------------------------------------
class Solution:
    def minSwaps(self, nums: List[int]) -> int:
        def digit_sum(x):
            return sum(map(int, str(x)))

        # the order we are aiming for
        want = sorted(nums, key=lambda x: (digit_sum(x), x))
        cur = nums[:]
        swaps = 0
        for i in range(len(cur)):
            if cur[i] == want[i]:
                continue
            # search for the value that belongs here
            j = cur.index(want[i], i + 1)
            cur[i], cur[j] = cur[j], cur[i]
            swaps += 1
        return swaps

# ---------------------------------------------------------------------
# Approach 2 of 2: Count the Cycles (optimal)
# Time: O(n log n) Space: O(n)
# ---------------------------------------------------------------------
class Solution:
    def minSwaps(self, nums: List[int]) -> int:
        n = len(nums)
        digit_sum = [sum(map(int, str(x))) for x in nums]
        # indices, by digit sum, then by value
        order = sorted(range(n), key=lambda i: (digit_sum[i], nums[i]))
        # target[i]: where nums[i] must end up
        target = [0] * n
        for k, i in enumerate(order):
            target[i] = k
        seen = [False] * n
        cycles = 0
        for i in range(n):
            if seen[i]:
                continue
            # a new cycle: walk it once
            cycles += 1
            j = i
            while not seen[j]:
                seen[j] = True
                j = target[j]
        # a cycle of length k takes k - 1 swaps
        return n - cycles
