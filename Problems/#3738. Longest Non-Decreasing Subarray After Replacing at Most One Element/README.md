# 3738. Longest Non-Decreasing Subarray After Replacing at Most One Element

**🟡&nbsp;Medium** · Array · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/)

## The problem in short

Replace at most one number, then return the longest non-decreasing subarray's length.

## Code

**[C++](%233738.%20Longest%20Non-Decreasing%20Subarray%20After%20Replacing%20at%20Most%20One%20Element.cpp)** · **[Java](%233738.%20Longest%20Non-Decreasing%20Subarray%20After%20Replacing%20at%20Most%20One%20Element.java)** · **[Python](%233738.%20Longest%20Non-Decreasing%20Subarray%20After%20Replacing%20at%20Most%20One%20Element.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Recount Every Run | `O(n^2)` | `O(n)` |
| 2 | Remember Every Run | `O(n)` | `O(n)` |
| 3 | Prefix and Suffix Arrays | `O(n)` | `O(n)` |
| 4 | Previous Run Length | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The replaced number can take any value, so it always extends the run on its left or on its right by one.
- It joins both runs into one only when nums\[i-1\] ≤ nums\[i+1\].
- Only adjacent runs can join, so the previous run's length is all the memory needed: O(1) space.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
