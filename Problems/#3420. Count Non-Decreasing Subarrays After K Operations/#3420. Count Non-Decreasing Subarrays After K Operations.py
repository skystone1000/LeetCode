# ========================================================================
# 3420. Count Non-Decreasing Subarrays After K Operations
# Difficulty: Hard
# Tags: Array, Stack, Segment Tree, Queue, Sliding Window, Monotonic
# Stack, Monotonic Queue
# URL:
# https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# ========================================================================

# ------------------------------------------------------------------------
# Approach 1 of 2: Grow From Every Left End
# Time: O(n²) Space: O(1)
# ------------------------------------------------------------------------
class Solution:
    def countNonDecreasingSubarrays(self, nums: List[int], k: int) -> int:
        n = len(nums)
        count = 0
        # try every left end
        for left in range(n):
            cost = 0
            top = nums[left]
            # grow right while the cost fits
            for right in range(left, n):
                top = max(top, nums[right])
                cost += top - nums[right]
                if cost > k:
                    break
                count += 1
        return count

# ------------------------------------------------------------------------
# Approach 2 of 2: Sliding Window, Monotonic Queue (optimal)
# Time: O(n) Space: O(n)
# ------------------------------------------------------------------------
class Solution:
    def countNonDecreasingSubarrays(self, nums: List[int], k: int) -> int:
        n = len(nums)
        count = 0
        cost = 0
        right = n - 1
        # indexes of the running maximums
        leaders = deque()
        for left in range(n - 1, -1, -1):
            # nums[left] takes over smaller leaders
            while leaders and nums[leaders[0]] <= nums[left]:
                j = leaders.popleft()
                end = right + 1
                if leaders:
                    end = leaders[0]
                gap = nums[left] - nums[j]
                cost += gap * (end - j)
            leaders.appendleft(left)
            # too expensive: drop the right end
            while cost > k:
                cost -= nums[leaders[-1]] - nums[right]
                if leaders[-1] == right:
                    leaders.pop()
                right -= 1
            count += right - left + 1
        return count
