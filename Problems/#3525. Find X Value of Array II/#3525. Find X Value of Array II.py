# ============================================================
# 3525. Find X Value of Array II
# Difficulty : Hard
# Tags       : Array, Math, Segment Tree
# URL        : https://leetcode.com/problems/find-x-value-of-array-ii/
# ============================================================
class Solution:
    def resultArray(self, nums: List[int], k: int, queries: List[List[int]]) -> List[int]:
        n = len(nums)
        size = 1
        while size < n:
            size <<= 1
        # Each node summarises one segment of the array:
        #   prod[i]   the product of the whole segment, mod k
        #   cnt[i][x] how many of its NON-EMPTY PREFIXES leave remainder x
        # Padding leaves keep prod 1 and an all-zero tally, so they are a true
        # identity for the merge: no product of their own, and no prefix.
        prod = [1] * (2 * size)
        cnt = [[0] * k for _ in range(2 * size)]
        for i, v in enumerate(nums):
            r = v % k
            prod[size + i] = r
            cnt[size + i][r] = 1

        def pull(i):
            l, r = 2 * i, 2 * i + 1
            prod[i] = prod[l] * prod[r] % k
            c = cnt[l][:]                   # prefixes that stay inside the left
            pl = prod[l]
            for x in range(k):              # one crossing into the right child
                if cnt[r][x]:               # carries the whole left child first
                    c[pl * x % k] += cnt[r][x]
            cnt[i] = c

        for i in range(size - 1, 0, -1):
            pull(i)

        res = []
        for idx, val, start, x in queries:
            i = size + idx                  # the update persists
            r = val % k
            prod[i] = r
            c = [0] * k
            c[r] = 1
            cnt[i] = c
            i >>= 1
            while i:
                pull(i)
                i >>= 1
            # Fold the covering nodes LEFT TO RIGHT. The merge is associative
            # but NOT commutative, so the order they combine in is the answer.
            acc = [0] * k
            p = 1
            l, hi = size + start, 2 * size
            while l < hi:
                if l & 1:
                    node = cnt[l]
                    for t in range(k):
                        if node[t]:
                            acc[p * t % k] += node[t]
                    p = p * prod[l] % k
                    l += 1
                l >>= 1
                hi >>= 1
            res.append(acc[x])
        return res
