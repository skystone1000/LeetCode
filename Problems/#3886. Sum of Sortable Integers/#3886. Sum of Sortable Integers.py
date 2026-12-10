# ==========================================================================
# 3886. Sum of Sortable Integers
# Difficulty: Hard
# Tags: Array, Math, Sorting, Enumeration
# URL: https://leetcode.com/problems/sum-of-sortable-integers/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ==========================================================================

# --------------------------------------------------------------------------
# Approach 1 of 2: Try Every Rotation
# Time: O(n²) Space: O(n)
# --------------------------------------------------------------------------
class Solution:
    def sortableIntegers(self, nums: list[int]) -> int:
        n = len(nums)
        # the order every block must reach
        s = sorted(nums)
        total = 0
        for k in range(1, n + 1):
            if n % k:
                continue
            ok = True
            for i in range(0, n, k):
                block, want = nums[i:i + k], s[i:i + k]
                # try every rotation of this block
                if not any(block[r:] + block[:r] == want for r in range(k)):
                    ok = False
                    break
            if ok:
                total += k
        return total

# --------------------------------------------------------------------------
# Approach 2 of 2: Count the Drops (optimal)
# Time: O(n · d(n)) Space: O(1)
# --------------------------------------------------------------------------
class Solution:
    def sortableIntegers(self, nums: list[int]) -> int:
        n = len(nums)
        total = 0
        for k in range(1, n + 1):
            # k must split nums evenly
            if n % k:
                continue
            ok, prev_max = True, 0
            for i in range(0, n, k):
                drops, lo, hi = 0, nums[i], nums[i]
                for j in range(i, i + k):
                    # the last cell wraps to the first
                    nxt = nums[j + 1] if j + 1 < i + k else nums[i]
                    if nums[j] > nxt:
                        drops += 1
                    lo, hi = min(lo, nums[j]), max(hi, nums[j])
                # one drop at most, no overlap behind
                if drops > 1 or lo < prev_max:
                    ok = False
                    break
                prev_max = hi
            if ok:
                total += k
        return total
