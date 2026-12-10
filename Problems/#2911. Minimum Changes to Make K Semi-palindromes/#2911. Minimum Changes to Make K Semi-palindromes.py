# =============================================================
# 2911. Minimum Changes to Make K Semi-palindromes
# Difficulty: Hard
# Tags: Two Pointers, String, Dynamic Programming
# URL:
# https://leetcode.com/problems/minimum-changes-to-make-k-semi-palindromes/
# 3 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# =============================================================

# -------------------------------------------------------------
# Approach 1 of 3: Try Every Split
# Time: O(2ⁿ · n²) Space: O(k)
# -------------------------------------------------------------
class Solution:
    def minimumChanges(self, s: str, k: int) -> int:
        return self.best(s, len(s), k)

    # changes to make s[i..j] semi-palindrome
    def cost(self, s, i, j):
        length = j - i + 1
        result = length
        # try every divisor d of the length
        for d in range(1, length):
            if length % d != 0:
                continue
            changes = 0
            # group r: i + r, i + r + d, ...
            for r in range(d):
                lo = i + r
                hi = j - d + 1 + r
                # compare the group end to end
                while lo < hi:
                    if s[lo] != s[hi]:
                        changes += 1
                    lo += d
                    hi -= d
            result = min(result, changes)
        return result

    # fewest changes for the first i letters in parts
    def best(self, s, i, parts):
        if parts == 1:
            # one piece: all of the first i letters
            return self.cost(s, 0, i - 1)
        result = i
        # the last piece is s[j..i-1]
        for j in range(2 * (parts - 1), i - 1):
            rest = self.best(s, j, parts - 1)
            result = min(result, rest + self.cost(s, j, i - 1))
        return result

# -------------------------------------------------------------
# Approach 2 of 3: Remember Every Answer
# Time: O(n³ log n) Space: O(n²)
# -------------------------------------------------------------
class Solution:
    def minimumChanges(self, s: str, k: int) -> int:
        n = len(s)
        # -1 means not solved yet
        self.memo = [[-1] * (k + 1) for _ in range(n + 1)]
        self.price = [[-1] * n for _ in range(n)]
        return self.best(s, n, k)

    # changes to make s[i..j] semi-palindrome
    def cost(self, s, i, j):
        # already priced?
        if self.price[i][j] != -1:
            return self.price[i][j]
        length = j - i + 1
        result = length
        # try every divisor d of the length
        for d in range(1, length):
            if length % d != 0:
                continue
            changes = 0
            # group r: i + r, i + r + d, ...
            for r in range(d):
                lo = i + r
                hi = j - d + 1 + r
                # compare the group end to end
                while lo < hi:
                    if s[lo] != s[hi]:
                        changes += 1
                    lo += d
                    hi -= d
            result = min(result, changes)
        self.price[i][j] = result
        return result

    # fewest changes for the first i letters in parts
    def best(self, s, i, parts):
        if parts == 1:
            # one piece: all of the first i letters
            return self.cost(s, 0, i - 1)
        # already solved?
        if self.memo[i][parts] != -1:
            return self.memo[i][parts]
        result = i
        # the last piece is s[j..i-1]
        for j in range(2 * (parts - 1), i - 1):
            rest = self.best(s, j, parts - 1)
            result = min(result, rest + self.cost(s, j, i - 1))
        self.memo[i][parts] = result
        return result

# -------------------------------------------------------------
# Approach 3 of 3: Fill the Table (optimal)
# Time: O(n³ log n) Space: O(n²)
# -------------------------------------------------------------
class Solution:
    def minimumChanges(self, s: str, k: int) -> int:
        n = len(s)
        big = 1000000
        # price[i][j]: changes for s[i..j]
        price = [[big] * n for _ in range(n)]
        for i in range(n):
            for j in range(i + 1, n):
                price[i][j] = self.cost(s, i, j)
        # t[i][p]: first i letters in p pieces
        t = [[big] * (k + 1) for _ in range(n + 1)]
        for i in range(2, n + 1):
            # one piece: all of the first i letters
            t[i][1] = price[0][i - 1]
        for p in range(2, k + 1):
            for i in range(2 * p, n + 1):
                # the last piece is s[j..i-1]
                for j in range(2 * (p - 1), i - 1):
                    total = t[j][p - 1] + price[j][i - 1]
                    t[i][p] = min(t[i][p], total)
        return t[n][k]

    # changes to make s[i..j] semi-palindrome
    def cost(self, s, i, j):
        length = j - i + 1
        result = length
        # try every divisor d of the length
        for d in range(1, length):
            if length % d != 0:
                continue
            changes = 0
            # group r: i + r, i + r + d, ...
            for r in range(d):
                lo = i + r
                hi = j - d + 1 + r
                # compare the group end to end
                while lo < hi:
                    if s[lo] != s[hi]:
                        changes += 1
                    lo += d
                    hi -= d
            result = min(result, changes)
        return result
