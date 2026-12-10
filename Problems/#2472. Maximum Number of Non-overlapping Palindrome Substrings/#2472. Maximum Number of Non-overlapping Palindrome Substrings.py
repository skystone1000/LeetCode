# ============================================================
# 2472. Maximum Number of Non-overlapping Palindrome Substrings
# Difficulty : Hard
# Tags       : Two Pointers, String, Dynamic Programming, Greedy
# URL        : https://leetcode.com/problems/maximum-number-of-non-overlapping-palindrome-substrings/
# ============================================================
class Solution:
    def maxPalindromes(self, s: str, k: int) -> int:
        n, ans, start = len(s), 0, 0
        # 2n-1 centres: c even is one character, c odd is the gap between two
        for c in range(2 * n - 1):
            l, r = c // 2, c // 2 + c % 2
            while l >= start and r < n and s[l] == s[r]:
                if r - l + 1 >= k:      # shortest valid span, so earliest end
                    ans += 1
                    start = r + 1       # nothing may start before here
                    break
                l -= 1
                r += 1
        return ans
