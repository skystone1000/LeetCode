# ================================================================
# 2060. Check if an Original String Exists Given Two Encoded
# Strings
# Difficulty: Hard
# Tags: String, Dynamic Programming
# URL:
# https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/
# 3 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ================================================================

# ----------------------------------------------------------------
# Approach 1 of 3: Walk Both Strings
# Time: O(3^(m+n)) Space: O(m + n)
# ----------------------------------------------------------------
class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        self.s1 = s1
        self.s2 = s2
        # gap = letters written by s1 minus letters by s2
        return self.solve(0, 0, 0)

    def solve(self, i, j, gap):
        s1, s2 = self.s1, self.s2
        # both strings used up: equal only with no gap
        if i == len(s1) and j == len(s2):
            return gap == 0
        # s1 has digits: read one, two or three of them
        if i < len(s1) and s1[i].isdigit():
            value = 0
            k = i
            while k < len(s1) and s1[k].isdigit():
                value = value * 10 + int(s1[k])
                k += 1
                if self.solve(k, j, gap + value):
                    return True
            return False
        # s2 has digits: the same, but the gap shrinks
        if j < len(s2) and s2[j].isdigit():
            value = 0
            k = j
            while k < len(s2) and s2[k].isdigit():
                value = value * 10 + int(s2[k])
                k += 1
                if self.solve(i, k, gap - value):
                    return True
            return False
        # s1 is ahead: its spare letter covers s2's letter
        if gap > 0:
            return j < len(s2) and self.solve(i, j + 1, gap - 1)
        # s2 is ahead: its spare letter covers s1's letter
        if gap < 0:
            return i < len(s1) and self.solve(i + 1, j, gap + 1)
        # no gap: two real letters must be equal
        if i < len(s1) and j < len(s2) and s1[i] == s2[j]:
            return self.solve(i + 1, j + 1, 0)
        return False

# ----------------------------------------------------------------
# Approach 2 of 3: Remember Each State
# Time: O(m·n·d) Space: O(m·n·d)
# ----------------------------------------------------------------
class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        self.s1 = s1
        self.s2 = s2
        # memo[(i, j, gap)] = the answer, once solved
        self.memo = {}
        return self.solve(0, 0, 0)

    def solve(self, i, j, gap):
        s1, s2 = self.s1, self.s2
        key = (i, j, gap)
        # solved already: return the stored answer
        if key in self.memo:
            return self.memo[key]
        answer = False
        if i == len(s1) and j == len(s2):
            answer = gap == 0
        elif i < len(s1) and s1[i].isdigit():
            value = 0
            k = i
            while k < len(s1) and s1[k].isdigit() and not answer:
                value = value * 10 + int(s1[k])
                k += 1
                answer = self.solve(k, j, gap + value)
        elif j < len(s2) and s2[j].isdigit():
            value = 0
            k = j
            while k < len(s2) and s2[k].isdigit() and not answer:
                value = value * 10 + int(s2[k])
                k += 1
                answer = self.solve(i, k, gap - value)
        elif gap > 0:
            answer = j < len(s2) and self.solve(i, j + 1, gap - 1)
        elif gap < 0:
            answer = i < len(s1) and self.solve(i + 1, j, gap + 1)
        elif i < len(s1) and j < len(s2) and s1[i] == s2[j]:
            answer = self.solve(i + 1, j + 1, 0)
        # store the answer before returning it
        self.memo[key] = answer
        return answer

# ----------------------------------------------------------------
# Approach 3 of 3: Table of Reachable Gaps (optimal)
# Time: O(m·n·d) Space: O(m·n·d)
# ----------------------------------------------------------------
class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        m, n = len(s1), len(s2)
        # dp[i][j] = every gap some call can reach at (i, j)
        dp = [[set() for _ in range(n + 1)] for _ in range(m + 1)]
        # the first call: nothing read, no gap
        dp[0][0].add(0)
        for i in range(m + 1):
            for j in range(n + 1):
                for gap in dp[i][j]:
                    # s1 has digits: one, two or three of them
                    if i < m and s1[i].isdigit():
                        value = 0
                        k = i
                        while k < m and s1[k].isdigit():
                            value = value * 10 + int(s1[k])
                            k += 1
                            dp[k][j].add(gap + value)
                    # s2 has digits: the gap shrinks
                    elif j < n and s2[j].isdigit():
                        value = 0
                        k = j
                        while k < n and s2[k].isdigit():
                            value = value * 10 + int(s2[k])
                            k += 1
                            dp[i][k].add(gap - value)
                    # s1 is ahead: cover one letter of s2
                    elif gap > 0:
                        if j < n:
                            dp[i][j + 1].add(gap - 1)
                    # s2 is ahead: cover one letter of s1
                    elif gap < 0:
                        if i < m:
                            dp[i + 1][j].add(gap + 1)
                    # no gap: the letters must be equal
                    elif i < m and j < n and s1[i] == s2[j]:
                        dp[i + 1][j + 1].add(0)
        # the base case: both used up with no gap
        return 0 in dp[m][n]
