# ============================================================
# 3524. Find X Value of Array I
# Difficulty : Medium
# Tags       : Array, Math, Dynamic Programming
# URL        : https://leetcode.com/problems/find-x-value-of-array-i/
# ============================================================
class Solution:
    def resultArray(self, nums: List[int], k: int) -> List[int]:
        res = [0] * k
        # cur[x] = how many subarrays ENDING at the current index
        # have a product leaving remainder x when divided by k.
        cur = [0] * k
        for v in nums:
            r = v % k                      # only the remainder matters
            nxt = [0] * k
            for x in range(k):             # extend every subarray by v
                if cur[x]:
                    nxt[x * r % k] += cur[x]
            nxt[r] += 1                    # the subarray that is just v
            cur = nxt
            for x in range(k):             # every one of them is an answer
                res[x] += cur[x]
        return res
