class Solution:
    def smallestIndex(self, nums: List[int]) -> int:
        # nums[i] <= 1000, so the digits of any value add to at most 27,
        # which 999 reaches. An index of 28 or more can therefore never be
        # matched, and there is no point scanning past index 27.
        limit = min(len(nums), 28)
        for i in range(limit):
            total = 0
            v = nums[i]
            while v:                 # peel one digit at a time off the right
                total += v % 10
                v //= 10
            if total == i:           # scanning left to right, the first hit
                return i             # is already the smallest such index
        return -1
