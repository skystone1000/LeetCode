# 3947. Maximum Number of Items From Sale II

**🟡&nbsp;Medium** · Array · Greedy · Sorting · Heap (Priority Queue) · [LeetCode ↗](https://leetcode.com/problems/maximum-number-of-items-from-sale-ii/)

<a href="https://youtu.be/WBxMramH6kQ"><img src="https://i.ytimg.com/vi/WBxMramH6kQ/maxresdefault.jpg" alt="Watch the full explainer: Maximum Number of Items From Sale II" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/WBxMramH6kQ)** · **[▶ Watch the Short](https://youtu.be/Zh61HV8DDGw)**

## The problem in short

Spend at most budget on copies. Each bought copy can bring one free copy of an item its factor divides, once per pair. Maximize total copies.

## Code

**[C++](%233947.%20Maximum%20Number%20of%20Items%20From%20Sale%20II.cpp)** · **[Java](%233947.%20Maximum%20Number%20of%20Items%20From%20Sale%20II.java)** · **[Python](%233947.%20Maximum%20Number%20of%20Items%20From%20Sale%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Buy One Copy at a Time | `O(n² + budget / cheapest)` | `O(n)` |
| 2 | Buy Whole Batches | `O(n log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Buying c copies of item i gives c + min(c, gain\[i\]) copies, so its first gain\[i\] copies are worth 2 and the rest are worth 1.
- Every copy worth 1 should be the cheapest item, so a copy worth 2 only helps when it costs less than 2 \* cheapest.
- gain comes from counting multiples of each factor, and each item's copies worth 2 are bought in one batch.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
