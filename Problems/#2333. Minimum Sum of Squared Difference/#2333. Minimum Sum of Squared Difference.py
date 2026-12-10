# ============================================================
# 2333. Minimum Sum of Squared Difference
# Difficulty : Medium
# Tags       : Array, Binary Search, Greedy, Sorting, Heap (Priority Queue)
# URL        : https://leetcode.com/problems/minimum-sum-of-squared-difference/
# ============================================================
class Solution:
    def minSumSquareDiff(self, nums1: list[int], nums2: list[int], k1: int, k2: int) -> int:
        cnt = [0] * 100001                 # cnt[g]: how many gaps of size g
        for a, b in zip(nums1, nums2):
            cnt[abs(a - b)] += 1
        k = k1 + k2                        # either array shrinks the same gap
        for g in range(100000, 0, -1):
            if k == 0:
                break
            m = min(cnt[g], k)             # lower m of them by one
            cnt[g] -= m
            cnt[g - 1] += m
            k -= m
        return sum(c * g * g for g, c in enumerate(cnt))   # square by bucket
