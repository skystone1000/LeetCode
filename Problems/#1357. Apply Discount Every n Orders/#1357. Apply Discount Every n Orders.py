# ====================================================================================
# 1357. Apply Discount Every n Orders
# Difficulty: Medium
# Tags: Array, Hash Table, Design
# URL: https://leetcode.com/problems/apply-discount-every-n-orders/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
# paste ONE of them into LeetCode.
# ====================================================================================

# ------------------------------------------------------------------------------------
# Approach 1 of 2: Search the Price List
# Time: O(m·P) per bill Space: O(P)
# ------------------------------------------------------------------------------------
class Cashier:

    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.n = n
        self.discount = discount
        self.count = 0
        self.products = products
        self.prices = prices

    def getBill(self, product: list[int], amount: list[int]) -> float:
        self.count += 1
        bill = 0.0
        for j in range(len(product)):
            # search the list for this product's price
            for i in range(len(self.products)):
                if self.products[i] == product[j]:
                    bill += amount[j] * self.prices[i]
        # every n-th customer gets the discount
        if self.count % self.n == 0:
            bill = bill * (100 - self.discount) / 100
        return bill

# ------------------------------------------------------------------------------------
# Approach 2 of 2: Hash Map and Counter (optimal)
# Time: O(m) per bill Space: O(P)
# ------------------------------------------------------------------------------------
class Cashier:

    def __init__(self, n: int, discount: int, products: list[int], prices: list[int]):
        self.n = n
        self.discount = discount
        self.count = 0
        # each product id maps to its price
        self.price = {}
        for i in range(len(products)):
            self.price[products[i]] = prices[i]

    def getBill(self, product: list[int], amount: list[int]) -> float:
        self.count += 1
        bill = 0.0
        for j in range(len(product)):
            bill += amount[j] * self.price[product[j]]
        # every n-th customer gets the discount
        if self.count % self.n == 0:
            bill = bill * (100 - self.discount) / 100
        return bill
