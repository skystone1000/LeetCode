# =========================================================================
# 3947. Maximum Number of Items From Sale II
# Difficulty: Medium
# Tags: Array, Greedy, Sorting, Heap (Priority Queue)
# URL: https://leetcode.com/problems/maximum-number-of-items-from-sale-ii/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# =========================================================================

# -------------------------------------------------------------------------
# Approach 1 of 2: Buy One Copy at a Time
# Time: O(n² + budget / cheapest) Space: O(n)
# -------------------------------------------------------------------------
class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)
        # sort the items by price, cheapest first
        items.sort(key=lambda item: item[1])
        cheapest = items[0][1]
        # gain[i]: other items whose factor item i divides
        gain = [0] * n
        for i in range(n):
            for j in range(n):
                if j != i and items[j][0] % items[i][0] == 0:
                    gain[i] += 1
        money = budget
        total = 0
        for i in range(n):
            price = items[i][1]
            # a double must cost less than 2 cheap copies
            if price >= 2 * cheapest:
                break
            # buy its copies worth 2, one at a time
            left = gain[i]
            while left > 0 and price <= money:
                money -= price
                total += 2
                left -= 1
        # other copies are worth 1: buy the cheapest
        total += money // cheapest
        return total

# -------------------------------------------------------------------------
# Approach 2 of 2: Buy Whole Batches (optimal)
# Time: O(n log n) Space: O(n)
# -------------------------------------------------------------------------
class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)
        # sort the items by price, cheapest first
        items.sort(key=lambda item: item[1])
        cheapest = items[0][1]
        # count[f]: how many items have factor f
        count = [0] * (n + 1)
        for factor, price in items:
            count[factor] += 1
        # multiples[f]: items whose factor f divides
        multiples = [0] * (n + 1)
        for f in range(1, n + 1):
            if count[f] > 0:
                for m in range(f, n + 1, f):
                    multiples[f] += count[m]
        money = budget
        total = 0
        for factor, price in items:
            # a double must cost less than 2 cheap copies
            if price >= 2 * cheapest:
                break
            # gain: every multiple except the item itself
            gain = multiples[factor] - 1
            # buy the whole batch, or what money allows
            take = min(gain, money // price)
            money -= take * price
            total += 2 * take
        # other copies are worth 1: buy the cheapest
        total += money // cheapest
        return total
