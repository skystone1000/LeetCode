# 3105. Longest Strictly Increasing or Strictly Decreasing Subarray

**🟢&nbsp;Easy** · Array · [LeetCode ↗](https://leetcode.com/problems/longest-strictly-increasing-or-strictly-decreasing-subarray/)

## The problem in short

Find the longest contiguous stretch of nums that only rises or only falls, with no equal neighbours inside it.

## Code

**[C++](%233105.%20Longest%20Strictly%20Increasing%20or%20Strictly%20Decreasing%20Subarray.cpp)** · **[Java](%233105.%20Longest%20Strictly%20Increasing%20or%20Strictly%20Decreasing%20Subarray.java)** · **[Python](%233105.%20Longest%20Strictly%20Increasing%20or%20Strictly%20Decreasing%20Subarray.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Grow From Every Start | `O(n²)` | `O(1)` |
| 2 | One Pass, Two Counters | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A run ending at i only depends on the run ending at i - 1 and on how nums\[i\] compares to nums\[i - 1\].
- Strictly means a tie is not a rise or a fall, so an equal pair resets both counters to 1.
- Two counters and one pass replace re-scanning from every start.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
