# ==============================================
# 3884. First Matching Character From Both Ends
# Difficulty: Easy
# Tags: Two Pointers, String
# URL:
# https://leetcode.com/problems/first-matching-character-from-both-ends/
# 2 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# ==============================================

# ----------------------------------------------
# Approach 1 of 2: Reverse and Compare
# Time: O(n) Space: O(n)
# ----------------------------------------------
class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        n = len(s)
        # reversed copy of s
        t = []
        for k in range(n - 1, -1, -1):
            t.append(s[k])
        # first index that agrees
        for i in range(n):
            if s[i] == t[i]:
                return i
        return -1

# ----------------------------------------------
# Approach 2 of 2: Two Pointers (optimal)
# Time: O(n) Space: O(1)
# ----------------------------------------------
class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        # one pointer at each end
        i = 0
        j = len(s) - 1
        # stop once they cross
        while i <= j:
            # both ends agree
            if s[i] == s[j]:
                return i
            i += 1
            j -= 1
        return -1
