# =======================================================
# 2567. Minimum Score by Changing Two Elements
# Difficulty: Medium
# Tags: Array, Greedy, Sorting
# URL:
# https://leetcode.com/problems/minimum-score-by-changing-two-elements/
# 2 approaches, brute force -> optimal. Each block below
# is a complete class Solution: paste ONE of them into
# LeetCode.
# =======================================================

# -------------------------------------------------------
# Approach 1 of 2: Try Every Pair
# Time: O(n³) Space: O(1)
# -------------------------------------------------------
class Solution:
    def minimizeSum(self, nums: List[int]) -> int:
        n = len(nums)
        best = float("inf")
        # try every pair of positions to change
        for i in range(n):
            for j in range(i + 1, n):
                # the range of the numbers we keep
                smallest = float("inf")
                largest = float("-inf")
                for k in range(n):
                    if k != i and k != j:
                        smallest = min(smallest, nums[k])
                        largest = max(largest, nums[k])
                best = min(best, largest - smallest)
        return best

# -------------------------------------------------------
# Approach 2 of 2: Sort and Trim the Ends (optimal)
# Time: O(n log n) Space: O(1)
# -------------------------------------------------------
class Solution:
    def minimizeSum(self, nums: List[int]) -> int:
        nums.sort()
        n = len(nums)
        # change the two smallest numbers
        change_low = nums[n - 1] - nums[2]
        # change the two largest numbers
        change_high = nums[n - 3] - nums[0]
        # change the smallest and the largest
        change_both = nums[n - 2] - nums[1]
        return min(change_low, change_high, change_both)
