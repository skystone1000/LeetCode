# ===========================================
# 278. First Bad Version
# Difficulty: Easy
# Tags: Binary Search, Interactive
# URL:
# https://leetcode.com/problems/first-bad-version/
# 2 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# ===========================================

# -------------------------------------------
# Approach 1 of 2: Linear Scan
# Time: O(n) Space: O(1)
# -------------------------------------------
class Solution:
    def firstBadVersion(self, n: int) -> int:
        # ask each version in order
        for v in range(1, n):
            # first bad one found
            if isBadVersion(v):
                return v
        # every earlier one was good
        return n

# -------------------------------------------
# Approach 2 of 2: Binary Search (optimal)
# Time: O(log n) Space: O(1)
# -------------------------------------------
class Solution:
    def firstBadVersion(self, n: int) -> int:
        # the answer is always in lo..hi
        lo = 1
        hi = n
        while lo < hi:
            # half the gap: no overflow
            mid = lo + (hi - lo) // 2
            if isBadVersion(mid):
                # mid or an earlier one
                hi = mid
            else:
                # a later one
                lo = mid + 1
        return lo
