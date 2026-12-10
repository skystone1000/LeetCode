# =========================================================
# 1352. Product of the Last K Numbers
# Difficulty: Medium
# Tags: Array, Math, Design, Data Stream, Prefix Sum
# URL:
# https://leetcode.com/problems/product-of-the-last-k-numbers/
# 2 approaches, brute force -> optimal. Each block below is
# a complete class Solution: paste ONE of them into
# LeetCode.
# =========================================================

# ---------------------------------------------------------
# Approach 1 of 2: Multiply the Last K
# Time: O(k) per query Space: O(n)
# ---------------------------------------------------------
class ProductOfNumbers:

    def __init__(self):
        # every number added so far
        self.nums = []

    def add(self, num: int) -> None:
        self.nums.append(num)

    def getProduct(self, k: int) -> int:
        n = len(self.nums)
        product = 1
        # multiply the last k numbers
        for i in range(n - k, n):
            product *= self.nums[i]
        return product

# ---------------------------------------------------------
# Approach 2 of 2: Prefix Products with Reset (optimal)
# Time: O(1) per call Space: O(n)
# ---------------------------------------------------------
class ProductOfNumbers:

    def __init__(self):
        # running products since the last zero
        self.prefix = [1]

    def add(self, num: int) -> None:
        if num == 0:
            # a zero wipes out every product
            self.prefix = [1]
        else:
            last = self.prefix[len(self.prefix) - 1]
            self.prefix.append(last * num)

    def getProduct(self, k: int) -> int:
        n = len(self.prefix)
        # the last k numbers include a zero
        if k >= n:
            return 0
        return self.prefix[n - 1] // self.prefix[n - 1 - k]
