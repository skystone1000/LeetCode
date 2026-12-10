# =================================================================
# 1201. Ugly Number III
# Difficulty: Medium
# Tags: Math, Binary Search, Combinatorics, Number Theory, Least
# Common Multiple, Euclidean Algorithm, Greatest Common Divisor,
# Inclusion-Exclusion Principle
# URL: https://leetcode.com/problems/ugly-number-iii/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# =================================================================

# -----------------------------------------------------------------
# Approach 1 of 2: Count Up One by One
# Time: O(answer) Space: O(1)
# -----------------------------------------------------------------
class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        count = 0
        x = 0
        # walk up one number at a time
        while count < n:
            x += 1
            # ugly if a, b or c divides x
            if x % a == 0 or x % b == 0 or x % c == 0:
                count += 1
        return x

# -----------------------------------------------------------------
# Approach 2 of 2: Binary Search + Inclusion-Exclusion (optimal)
# Time: O(log M) Space: O(1)
# -----------------------------------------------------------------
class Solution:
    def nthUglyNumber(self, n: int, a: int, b: int, c: int) -> int:
        # numbers two or three of them divide
        ab = self.lcm(a, b)
        ac = self.lcm(a, c)
        bc = self.lcm(b, c)
        abc = self.lcm(ab, c)
        lo = 1
        hi = 2000000000
        while lo < hi:
            mid = (lo + hi) // 2
            # ugly numbers from 1 to mid
            count = mid // a + mid // b + mid // c
            count -= mid // ab + mid // ac + mid // bc
            count += mid // abc
            if count >= n:
                # mid is enough, so try smaller
                hi = mid
            else:
                lo = mid + 1
        return lo

    def lcm(self, x: int, y: int) -> int:
        return x // self.gcd(x, y) * y

    def gcd(self, x: int, y: int) -> int:
        while y != 0:
            rest = x % y
            x = y
            y = rest
        return x
