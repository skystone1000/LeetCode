# 2916. Subarrays Distinct Element Sum of Squares II

**🔴&nbsp;Hard** · Array · Hash Table · Binary Indexed Tree · Segment Tree · [LeetCode ↗](https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-ii/)

<a href="https://youtu.be/4fBw73YUhtU"><img src="https://i.ytimg.com/vi/4fBw73YUhtU/maxresdefault.jpg" alt="Watch the full explainer: Subarrays Distinct Element Sum of Squares II" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/4fBw73YUhtU)** · **[▶ Watch the Short](https://youtu.be/vsROgZR7fnQ)**

## The problem in short

Every subarray scores its number of distinct values, squared. Add up all the scores, modulo 10^9 + 7, for up to 10^5 elements.

## Code

**[C++](%232916.%20Subarrays%20Distinct%20Element%20Sum%20of%20Squares%20II.cpp)** · **[Java](%232916.%20Subarrays%20Distinct%20Element%20Sum%20of%20Squares%20II.java)** · **[Python](%232916.%20Subarrays%20Distinct%20Element%20Sum%20of%20Squares%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Grow From Each Start | `O(n²)` | `O(n)` |
| 2 | Sweep the End, Bump Every Start | `O(n²)` | `O(n)` |
| 3 | Sweep + Segment Tree | `O(n log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- When a new element arrives, only the starts after its value's previous occurrence gain a distinct value, and they all gain exactly one.
- A count that grows by one changes its square by twice the count plus one, so the sum of squares needs only the sum of the counts being bumped.
- Range add plus range sum is a segment tree's job, which turns the quadratic sweep into n log n.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
