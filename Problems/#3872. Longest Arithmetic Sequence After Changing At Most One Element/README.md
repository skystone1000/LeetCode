# 3872. Longest Arithmetic Sequence After Changing At Most One Element

**🟡&nbsp;Medium** · Array · Enumeration · [LeetCode ↗](https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/)

<a href="https://youtu.be/NL0Aptr9eTg"><img src="https://i.ytimg.com/vi/NL0Aptr9eTg/maxresdefault.jpg" alt="Watch the full explainer: Longest Arithmetic Sequence After Changing At Most One Element" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/NL0Aptr9eTg)** · **[▶ Watch the Short](https://youtu.be/Prjqozli0TI)**

## The problem in short

Replace at most one number, then return the longest subarray whose consecutive differences are all equal.

## Code

**[C++](%233872.%20Longest%20Arithmetic%20Sequence%20After%20Changing%20At%20Most%20One%20Element.cpp)** · **[Java](%233872.%20Longest%20Arithmetic%20Sequence%20After%20Changing%20At%20Most%20One%20Element.java)** · **[Python](%233872.%20Longest%20Arithmetic%20Sequence%20After%20Changing%20At%20Most%20One%20Element.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Replacement | `O(n^2)` | `O(1)` |
| 2 | Left and Right Runs | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The replaced number can take any value, so it always extends the run on its left or on its right by one.
- It joins both runs only when the gap between its neighbors is even and half of it matches their steps.
- Precompute the run ending at every index and the run starting at every index, then try each index in O(1).

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
