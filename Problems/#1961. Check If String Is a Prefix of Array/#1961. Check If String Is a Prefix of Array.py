# =============================================================
# 1961. Check If String Is a Prefix of Array
# Difficulty: Easy
# Tags: Array, Two Pointers, String
# URL:
# https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# =============================================================

# -------------------------------------------------------------
# Approach 1 of 2: Build Each Prefix
# Time: O(m · n) Space: O(n)
# -------------------------------------------------------------
class Solution:
    def isPrefixString(self, s: str, words: list[str]) -> bool:
        built = ""
        for word in words:
            # glue on the next word
            built += word
            if built == s:
                return True
            # already as long as s
            if len(built) >= len(s):
                return False
        return False

# -------------------------------------------------------------
# Approach 2 of 2: One Pointer Through s (optimal)
# Time: O(n) Space: O(1)
# -------------------------------------------------------------
class Solution:
    def isPrefixString(self, s: str, words: list[str]) -> bool:
        n = len(s)
        # next character of s to match
        pos = 0
        for word in words:
            for ch in word:
                # s ran out or differs
                if pos == n or s[pos] != ch:
                    return False
                pos += 1
            # s ends on a word edge
            if pos == n:
                return True
        return False
