# =======================================================================================================================
# 3946. Maximum Number of Items From Sale I
# Difficulty: Medium
# Tags: Array, Dynamic Programming, Greedy
# URL: https://leetcode.com/problems/maximum-number-of-items-from-sale-i/
# 3 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE of them into LeetCode.
# =======================================================================================================================

# -----------------------------------------------------------------------------------------------------------------------
# Approach 1 of 3: Try Every Item
# Time: O(2ⁿ) Space: O(n)
# -----------------------------------------------------------------------------------------------------------------------
class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)
        cheapest = items[0][1]
        # gain[i]: copies from the first copy of item i,
        # itself plus every item whose factor it divides
        gain = [0] * n
        for i in range(n):
            cheapest = min(cheapest, items[i][1])
            for j in range(n):
                if items[j][0] % items[i][0] == 0:
                    gain[i] += 1
        return self.most(items, gain, cheapest, n, budget)

    # most copies from the first i items with b to spend
    def most(self, items: List[List[int]], gain: List[int], cheapest: int, i: int, b: int) -> int:
        # no items left: every extra copy is worth 1,
        # so spend all of b on the cheapest item
        if i == 0:
            return b // cheapest
        # skip item i - 1
        result = self.most(items, gain, cheapest, i - 1, b)
        price = items[i - 1][1]
        # or buy its first copy and keep the rest
        if price <= b:
            result = max(result, gain[i - 1] + self.most(items, gain, cheapest, i - 1, b - price))
        return result

# -----------------------------------------------------------------------------------------------------------------------
# Approach 2 of 3: Remember Every Answer
# Time: O(n² + n · budget) Space: O(n · budget)
# -----------------------------------------------------------------------------------------------------------------------
class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)
        cheapest = items[0][1]
        # gain[i]: copies from the first copy of item i,
        # itself plus every item whose factor it divides
        gain = [0] * n
        for i in range(n):
            cheapest = min(cheapest, items[i][1])
            for j in range(n):
                if items[j][0] % items[i][0] == 0:
                    gain[i] += 1
        # memo[i][b] is -1 until it is solved
        memo = [[-1] * (budget + 1) for _ in range(n + 1)]
        return self.most(items, gain, cheapest, n, budget, memo)

    # most copies from the first i items with b to spend
    def most(self, items: List[List[int]], gain: List[int], cheapest: int, i: int, b: int, memo: List[List[int]]) -> int:
        # solved already? return the stored answer
        if memo[i][b] != -1:
            return memo[i][b]
        # no items left: every extra copy is worth 1,
        # so spend all of b on the cheapest item
        if i == 0:
            return b // cheapest
        # skip item i - 1
        result = self.most(items, gain, cheapest, i - 1, b, memo)
        price = items[i - 1][1]
        # or buy its first copy and keep the rest
        if price <= b:
            result = max(result, gain[i - 1] + self.most(items, gain, cheapest, i - 1, b - price, memo))
        # store the answer before returning it
        memo[i][b] = result
        return result

# -----------------------------------------------------------------------------------------------------------------------
# Approach 3 of 3: Fill the Table (optimal)
# Time: O(n² + n · budget) Space: O(n · budget)
# -----------------------------------------------------------------------------------------------------------------------
class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)
        cheapest = items[0][1]
        # gain[i]: copies from the first copy of item i,
        # itself plus every item whose factor it divides
        gain = [0] * n
        for i in range(n):
            cheapest = min(cheapest, items[i][1])
            for j in range(n):
                if items[j][0] % items[i][0] == 0:
                    gain[i] += 1
        # t[i][b]: most copies from the first i items with b to spend
        t = [[0] * (budget + 1) for _ in range(n + 1)]
        # no items: spend all of b on the cheapest item
        for b in range(budget + 1):
            t[0][b] = b // cheapest
        for i in range(1, n + 1):
            price = items[i - 1][1]
            for b in range(budget + 1):
                # skip item i - 1
                t[i][b] = t[i - 1][b]
                # or buy its first copy and keep the rest
                if price <= b:
                    t[i][b] = max(t[i][b], gain[i - 1] + t[i - 1][b - price])
        return t[n][budget]
