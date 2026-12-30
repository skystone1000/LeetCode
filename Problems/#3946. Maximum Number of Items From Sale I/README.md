# 3946. Maximum Number of Items From Sale I

**🟡&nbsp;Medium** · Array · Dynamic Programming · Greedy · [LeetCode ↗](https://leetcode.com/problems/maximum-number-of-items-from-sale-i/)

<a href="https://youtu.be/3OApGRXuxSU"><img src="https://i.ytimg.com/vi/3OApGRXuxSU/maxresdefault.jpg" alt="Watch the full explainer: Maximum Number of Items From Sale I" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/3OApGRXuxSU)** · **[▶ Watch the Short](https://youtu.be/V6EdcGodLuo)**

## The problem in short

Spend at most budget on item copies. Each item's first copy also earns a free copy of every item its factor divides. Maximize total copies.

## Code

**[C++](%233946.%20Maximum%20Number%20of%20Items%20From%20Sale%20I.cpp)** · **[Java](%233946.%20Maximum%20Number%20of%20Items%20From%20Sale%20I.java)** · **[Python](%233946.%20Maximum%20Number%20of%20Items%20From%20Sale%20I.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Item | `O(2ⁿ)` | `O(n)` |
| 2 | Remember Every Answer | `O(n² + n · budget)` | `O(n · budget)` |
| 3 | Fill the Table | `O(n² + n · budget)` | `O(n · budget)` |

Each file has every approach, in this order.

## Key insights

- Only the first copy of an item earns free copies, so its value is gain\[i\]: every item whose factor factor\_i divides.
- Every extra copy is worth exactly 1, so the cheapest item is always the best extra buy.
- What remains is 0/1 knapsack on first copies, with b / cheapest as the base case.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
