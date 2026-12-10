# ============================================================
# 2897. Apply Operations on Array to Maximize Sum of Squares
# Difficulty : Hard
# Tags       : Array, Hash Table, Greedy, Bit Manipulation
# URL        : https://leetcode.com/problems/apply-operations-on-array-to-maximize-sum-of-squares/
# ============================================================
class Solution:
    def maxSum(self, nums: List[int], k: int) -> int:
        MOD = 10**9 + 7
        # The operation only moves set bits from one number to another, so
        # the count of numbers holding each bit never changes. Count them.
        cnt = [0] * 31
        for x in nums:
            for b in range(31):
                if x >> b & 1:
                    cnt[b] += 1
        ans = 0
        # Build the k largest numbers one at a time: each takes one set bit
        # from every column that still has one. Squares reward the biggest.
        for _ in range(k):
            x = 0
            for b in range(31):
                if cnt[b]:
                    cnt[b] -= 1
                    x |= 1 << b
            ans = (ans + x * x) % MOD
        return ans
