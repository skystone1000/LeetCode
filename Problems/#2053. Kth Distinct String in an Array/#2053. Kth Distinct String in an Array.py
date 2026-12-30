# =======================================================
# 2053. Kth Distinct String in an Array
# Difficulty: Easy
# Tags: Array, Hash Table, String, Counting
# URL:
# https://leetcode.com/problems/kth-distinct-string-in-an-array/
# 2 approaches, brute force -> optimal. Each block below
# is a complete class Solution: paste ONE of them into
# LeetCode.
# =======================================================

# -------------------------------------------------------
# Approach 1 of 2: Recount Every String
# Time: O(n^2 · m) Space: O(1)
# -------------------------------------------------------
class Solution:
    def kthDistinct(self, arr: list[str], k: int) -> str:
        for s in arr:
            # count the copies of s
            count = 0
            for t in arr:
                if t == s:
                    count += 1
            # a distinct one lowers k
            if count == 1:
                k -= 1
                if k == 0:
                    return s
        # too few distinct strings
        return ""

# -------------------------------------------------------
# Approach 2 of 2: Count Once, Then Walk (optimal)
# Time: O(n · m) Space: O(n · m)
# -------------------------------------------------------
class Solution:
    def kthDistinct(self, arr: list[str], k: int) -> str:
        # count every string once
        count = {}
        for s in arr:
            count[s] = count.get(s, 0) + 1
        # then walk in the original order
        for s in arr:
            # skip strings that repeat
            if count[s] > 1:
                continue
            # a distinct one lowers k
            k -= 1
            if k == 0:
                return s
        # too few distinct strings
        return ""
