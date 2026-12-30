# 1357. Apply Discount Every n Orders

**🟡&nbsp;Medium** · Array · Hash Table · Design · [LeetCode ↗](https://leetcode.com/problems/apply-discount-every-n-orders/)

<a href="https://youtu.be/glaLpb5zQJI"><img src="https://i.ytimg.com/vi/glaLpb5zQJI/maxresdefault.jpg" alt="Watch the full explainer: Apply Discount Every n Orders" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/glaLpb5zQJI)** · **[▶ Watch the Short](https://youtu.be/3AGRxL0EodA)**

## The problem in short

Build a cashier that totals each customer's bill from a price list and gives every n-th customer a percentage discount.

## Code

**[C++](%231357.%20Apply%20Discount%20Every%20n%20Orders.cpp)** · **[Java](%231357.%20Apply%20Discount%20Every%20n%20Orders.java)** · **[Python](%231357.%20Apply%20Discount%20Every%20n%20Orders.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Search the Price List | `O(m·P) per bill` | `O(P)` |
| 2 | Hash Map and Counter | `O(m) per bill` | `O(P)` |

Each file has every approach, in this order.

## Key insights

- A hash map from product id to price turns every item of a bill into one lookup.
- One counter is all the state the discount needs: customer count % n == 0 means this bill is discounted.
- Paying (100 - discount) / 100 of the bill is the same as taking discount percent off.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
