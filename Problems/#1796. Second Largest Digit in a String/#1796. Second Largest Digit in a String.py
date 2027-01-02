# =========================================
# 1796. Second Largest Digit in a String
# Difficulty: Easy
# Tags: Hash Table, String
# URL:
# https://leetcode.com/problems/second-largest-digit-in-a-string/
# 2 approaches, brute force -> optimal.
# Each block below is a complete class
# Solution: paste ONE of them into
# LeetCode.
# =========================================

# -----------------------------------------
# Approach 1 of 2: Sort the Digits
# Time: O(n log n) Space: O(n)
# -----------------------------------------
class Solution:
    def secondHighest(self, s: str) -> int:
        # keep every digit we see
        digits = []
        for ch in s:
            if ch.isdigit():
                digits.append(int(ch))
        # largest first
        digits.sort(reverse=True)
        # the first one below the top
        for d in digits:
            if d < digits[0]:
                return d
        return -1

# -----------------------------------------
# Approach 2 of 2: Track the Top Two
# (optimal)
# Time: O(n) Space: O(1)
# -----------------------------------------
class Solution:
    def secondHighest(self, s: str) -> int:
        # -1 means none found yet
        first = -1
        second = -1
        for ch in s:
            # skip the letters
            if not ch.isdigit():
                continue
            d = int(ch)
            if d > first:
                # old top drops to second
                second = first
                first = d
            elif d < first and d > second:
                # it sits between the two
                second = d
        return second
