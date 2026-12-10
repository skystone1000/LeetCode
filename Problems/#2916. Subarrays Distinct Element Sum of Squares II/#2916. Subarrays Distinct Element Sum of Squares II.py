# ==========================================================
# 2916. Subarrays Distinct Element Sum of Squares II
# Difficulty: Hard
# Tags: Array, Hash Table, Binary Indexed Tree, Segment Tree
# URL:
# https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-ii/
# 3 approaches, brute force -> optimal. Each block below is
# a complete class Solution: paste ONE of them into
# LeetCode.
# ==========================================================

# ----------------------------------------------------------
# Approach 1 of 3: Grow From Each Start
# Time: O(n²) Space: O(n)
# ----------------------------------------------------------
class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        total = 0
        # every start i
        for i in range(n):
            seen = set()
            # grow the end j to the right
            for j in range(i, n):
                seen.add(nums[j])
                d = len(seen)
                total += d * d
        return total % MOD

# ----------------------------------------------------------
# Approach 2 of 3: Sweep the End, Bump Every Start
# Time: O(n²) Space: O(n)
# ----------------------------------------------------------
class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        # f[i] = distinct count of nums[i..j]
        f = [0] * n
        last = {}
        sq = ans = 0
        for j, v in enumerate(nums):
            p = last.get(v, -1)
            last[v] = j
            # starts after p gain v
            for i in range(p + 1, j + 1):
                # (f+1)^2 - f^2 = 2f + 1
                sq += 2 * f[i] + 1
                f[i] += 1
            # sq sums every start
            ans = (ans + sq) % MOD
        return ans

# ----------------------------------------------------------
# Approach 3 of 3: Sweep + Segment Tree (optimal)
# Time: O(n log n) Space: O(n)
# ----------------------------------------------------------
class Solution:
    def sumCounts(self, nums: List[int]) -> int:
        MOD = 10**9 + 7
        n = len(nums)
        # sum[x]: f over node x's range, minus
        # the bumps its ancestors still hold
        total = [0] * (4 * n)
        tag = [0] * (4 * n)

        # add one to f[l..r]; return the old sum
        def bump(x, a, b, l, r, above):
            if r < a or b < l:
                return 0
            k = min(b, r) - max(a, l) + 1
            if l <= a and b <= r:
                # fully covered: tag it, stop here
                old = total[x] + above * k
                tag[x] += 1
            else:
                m = (a + b) // 2
                down = above + tag[x]
                old = bump(2 * x, a, m, l, r, down)
                old += bump(2 * x + 1, m + 1, b, l, r, down)
            total[x] += k
            return old

        last = {}
        sq = ans = 0
        for j, v in enumerate(nums):
            p = last.get(v, -1)
            last[v] = j
            # starts p+1..j gain one: +2f+1 each
            old = bump(1, 0, n - 1, p + 1, j, 0)
            sq = (sq + 2 * old + j - p) % MOD
            ans = (ans + sq) % MOD
        return ans
