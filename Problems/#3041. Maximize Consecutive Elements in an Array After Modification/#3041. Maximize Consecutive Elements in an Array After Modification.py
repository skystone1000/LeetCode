# ========================================================================================
# 3041. Maximize Consecutive Elements in an Array After Modification
# Difficulty: Hard
# Tags: Array, Dynamic Programming, Sorting
# URL:
# https://leetcode.com/problems/maximize-consecutive-elements-in-an-array-after-modification/
# 4 approaches, brute force -> optimal. Each block below is a complete class Solution:
# paste ONE of them into LeetCode.
# ========================================================================================

# ----------------------------------------------------------------------------------------
# Approach 1 of 4: Try Every Earlier Number
# Time: O(2ⁿ) Space: O(n)
# ----------------------------------------------------------------------------------------
class Solution:
    def maxSelectedElements(self, nums: List[int]) -> int:
        nums.sort()
        n = len(nums)
        best = 0
        # every element can end the run,
        # kept as it is or raised by 1
        for i in range(n):
            for raised in range(2):
                best = max(best, self.longest(nums, i, raised))
        return best

    # longest run that ends on nums[i] + raised,
    # using only nums[0..i]
    def longest(self, nums: List[int], i: int, raised: int) -> int:
        value = nums[i] + raised
        # the element alone is a run of 1
        result = 1
        # an earlier element must land on value - 1
        for j in range(i):
            for raised_j in range(2):
                if nums[j] + raised_j == value - 1:
                    result = max(result, 1 + self.longest(nums, j, raised_j))
        return result

# ----------------------------------------------------------------------------------------
# Approach 2 of 4: Remember Every Answer
# Time: O(n²) Space: O(n)
# ----------------------------------------------------------------------------------------
class Solution:
    def maxSelectedElements(self, nums: List[int]) -> int:
        nums.sort()
        n = len(nums)
        # memo[i][raised] is -1 until it is solved
        memo = [[-1, -1] for _ in range(n)]
        best = 0
        # every element can end the run,
        # kept as it is or raised by 1
        for i in range(n):
            for raised in range(2):
                best = max(best, self.longest(nums, i, raised, memo))
        return best

    # longest run that ends on nums[i] + raised,
    # using only nums[0..i]
    def longest(self, nums: List[int], i: int, raised: int, memo: List[List[int]]) -> int:
        # solved already? return the stored answer
        if memo[i][raised] != -1:
            return memo[i][raised]
        value = nums[i] + raised
        # the element alone is a run of 1
        result = 1
        # an earlier element must land on value - 1
        for j in range(i):
            for raised_j in range(2):
                if nums[j] + raised_j == value - 1:
                    result = max(result, 1 + self.longest(nums, j, raised_j, memo))
        # store the answer before returning it
        memo[i][raised] = result
        return result

# ----------------------------------------------------------------------------------------
# Approach 3 of 4: Fill the Table
# Time: O(n²) Space: O(n)
# ----------------------------------------------------------------------------------------
class Solution:
    def maxSelectedElements(self, nums: List[int]) -> int:
        nums.sort()
        n = len(nums)
        # t[i][raised]: longest run that ends on
        # nums[i] + raised, using only nums[0..i]
        # every cell starts at 1, the element alone
        t = [[1, 1] for _ in range(n)]
        best = 0
        for i in range(n):
            for raised in range(2):
                value = nums[i] + raised
                # an earlier cell must end on value - 1
                for j in range(i):
                    for raised_j in range(2):
                        if nums[j] + raised_j == value - 1:
                            t[i][raised] = max(t[i][raised], t[j][raised_j] + 1)
                best = max(best, t[i][raised])
        return best

# ----------------------------------------------------------------------------------------
# Approach 4 of 4: One Count per Value (optimal)
# Time: O(n log n) Space: O(n)
# ----------------------------------------------------------------------------------------
class Solution:
    def maxSelectedElements(self, nums: List[int]) -> int:
        nums.sort()
        # best[v]: longest run ending on value v
        best = {}
        answer = 0
        for x in nums:
            # raise x to x + 1 first,
            # so it only extends runs made before it
            best[x + 1] = max(best.get(x + 1, 0), best.get(x, 0) + 1)
            # then keep x as it is
            best[x] = max(best.get(x, 0), best.get(x - 1, 0) + 1)
            answer = max(answer, best[x], best[x + 1])
        return answer
