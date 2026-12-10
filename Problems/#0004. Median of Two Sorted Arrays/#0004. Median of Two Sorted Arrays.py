# ================================================================================
# 4. Median of Two Sorted Arrays
# Difficulty: Hard
# Tags: Array, Binary Search, Divide and Conquer
# URL: https://leetcode.com/problems/median-of-two-sorted-arrays/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ================================================================================

# --------------------------------------------------------------------------------
# Approach 1 of 2: Merge, Then Take the Middle
# Time: O(m + n) Space: O(m + n)
# --------------------------------------------------------------------------------
class Solution:
    def findMedianSortedArrays(self, nums1: List[int], nums2: List[int]) -> float:
        m = len(nums1)
        n = len(nums2)
        merged = []
        i = 0
        j = 0
        # take the smaller front number each time
        while i < m and j < n:
            if nums1[i] <= nums2[j]:
                merged.append(nums1[i])
                i += 1
            else:
                merged.append(nums2[j])
                j += 1
        # one array ran out: copy the other
        while i < m:
            merged.append(nums1[i])
            i += 1
        while j < n:
            merged.append(nums2[j])
            j += 1
        # the middle of the merged array
        mid = (m + n) // 2
        if (m + n) % 2 == 1:
            return float(merged[mid])
        return (merged[mid - 1] + merged[mid]) / 2

# --------------------------------------------------------------------------------
# Approach 2 of 2: Binary Search the Cut (optimal)
# Time: O(log min(m, n)) Space: O(1)
# --------------------------------------------------------------------------------
class Solution:
    def findMedianSortedArrays(self, nums1: List[int], nums2: List[int]) -> float:
        # binary search the shorter array
        if len(nums1) > len(nums2):
            nums1, nums2 = nums2, nums1
        m = len(nums1)
        n = len(nums2)
        # how many numbers sit left of the cut
        half = (m + n + 1) // 2
        lo = 0
        hi = m
        while lo <= hi:
            # take i from nums1 and j from nums2
            i = (lo + hi) // 2
            j = half - i
            # a missing neighbour counts as -inf or +inf
            left1 = float("-inf")
            if i > 0:
                left1 = nums1[i - 1]
            right1 = float("inf")
            if i < m:
                right1 = nums1[i]
            left2 = float("-inf")
            if j > 0:
                left2 = nums2[j - 1]
            right2 = float("inf")
            if j < n:
                right2 = nums2[j]
            if left1 > right2:
                # too many from nums1: move the cut left
                hi = i - 1
            elif left2 > right1:
                # too few from nums1: move the cut right
                lo = i + 1
            elif (m + n) % 2 == 1:
                # odd: the median is the biggest left number
                return float(max(left1, left2))
            else:
                # even: average the two middle numbers
                return (max(left1, left2) + min(right1, right2)) / 2
        return 0.0
