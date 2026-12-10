# ==================================================================================
# 1385. Find the Distance Value Between Two Arrays
# Difficulty: Easy
# Tags: Array, Two Pointers, Binary Search, Sorting
# URL: https://leetcode.com/problems/find-the-distance-value-between-two-arrays/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ==================================================================================

# ----------------------------------------------------------------------------------
# Approach 1 of 2: Check Every Pair
# Time: O(n · m) Space: O(1)
# ----------------------------------------------------------------------------------
class Solution:
    def findTheDistanceValue(self, arr1: list[int], arr2: list[int], d: int) -> int:
        count = 0
        for x in arr1:
            # look for a value within d of x
            close = False
            for y in arr2:
                if abs(x - y) <= d:
                    close = True
                    break
            # nothing close: x counts
            if not close:
                count += 1
        return count

# ----------------------------------------------------------------------------------
# Approach 2 of 2: Sort, Then Binary Search (optimal)
# Time: O((n + m) log m) Space: O(1)
# ----------------------------------------------------------------------------------
class Solution:
    def findTheDistanceValue(self, arr1: list[int], arr2: list[int], d: int) -> int:
        # sort once, so we can binary search
        arr2.sort()
        count = 0
        for x in arr1:
            # find the first value >= x - d
            lo, hi = 0, len(arr2) - 1
            while lo < hi:
                mid = (lo + hi) // 2
                if arr2[mid] >= x - d:
                    hi = mid
                else:
                    lo = mid + 1
            # even that one is too far: x counts
            if abs(arr2[lo] - x) > d:
                count += 1
        return count
