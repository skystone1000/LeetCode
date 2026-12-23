# ==========================================
# 2262. Total Appeal of A String
# Difficulty: Hard
# Tags: Hash Table, String, Dynamic
# Programming
# URL:
# https://leetcode.com/problems/total-appeal-of-a-string/
# 3 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# ==========================================

# ------------------------------------------
# Approach 1 of 3: Grow Every Substring
# Time: O(n^2) Space: O(1)
# ------------------------------------------
class Solution:
    def appealSum(self, s: str) -> int:
        n = len(s)
        total = 0
        # every start of a substring
        for start in range(n):
            seen = set()
            # grow the end one step
            for end in range(start, n):
                seen.add(s[end])
                # appeal = distinct
                # count
                total += len(seen)
        return total

# ------------------------------------------
# Approach 2 of 3: Running Sum by End
# Time: O(n) Space: O(1)
# ------------------------------------------
class Solution:
    def appealSum(self, s: str) -> int:
        # last index of each letter
        last = [-1] * 26
        # appeal sum of substrings
        # that end here
        ending = 0
        total = 0
        for i in range(len(s)):
            c = ord(s[i]) - ord('a')
            # starts after last[c] gain
            # one
            ending += i - last[c]
            total += ending
            last[c] = i
        return total

# ------------------------------------------
# Approach 3 of 3: Count Each Character's
# Share (optimal)
# Time: O(n) Space: O(1)
# ------------------------------------------
class Solution:
    def appealSum(self, s: str) -> int:
        n = len(s)
        # last index of each letter
        last = [-1] * 26
        total = 0
        for i in range(n):
            c = ord(s[i]) - ord('a')
            # starts after last copy
            # times every end
            total += (i - last[c]) * (n - i)
            last[c] = i
        return total
