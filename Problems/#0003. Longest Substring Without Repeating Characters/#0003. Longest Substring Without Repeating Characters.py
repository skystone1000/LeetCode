# ====================================================
# 3. Longest Substring Without Repeating Characters
# Difficulty: Medium
# Tags: Hash Table, String, Sliding Window
# URL:
# https://leetcode.com/problems/longest-substring-without-repeating-characters/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of
# them into LeetCode.
# ====================================================

# ----------------------------------------------------
# Approach 1 of 2: Grow From Every Start
# Time: O(n²) Space: O(n)
# ----------------------------------------------------
class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        n = len(s)
        best = 0
        # try every starting index
        for start in range(n):
            # characters in this window
            seen = set()
            end = start
            while end < n and s[end] not in seen:
                seen.add(s[end])
                end += 1
            best = max(best, end - start)
        return best

# ----------------------------------------------------
# Approach 2 of 2: Sliding Window, Last Seen (optimal)
# Time: O(n) Space: O(n)
# ----------------------------------------------------
class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        # last index of each character
        last = {}
        best = 0
        left = 0
        for right in range(len(s)):
            c = s[right]
            # a repeat inside the window
            if c in last and last[c] >= left:
                left = last[c] + 1
            last[c] = right
            best = max(best, right - left + 1)
        return best
