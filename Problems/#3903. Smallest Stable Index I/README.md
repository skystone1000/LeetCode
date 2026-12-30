# 3903. Smallest Stable Index I

**🟢&nbsp;Easy** · Array · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/smallest-stable-index-i/)

## The problem in short

Score each index by the largest value on its left minus the smallest on its right. Return the first index scoring at most k.

## Code

**[C++](%233903.%20Smallest%20Stable%20Index%20I.cpp)** · **[Java](%233903.%20Smallest%20Stable%20Index%20I.java)** · **[Python](%233903.%20Smallest%20Stable%20Index%20I.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Recompute Both Ends | `O(n^2)` | `O(1)` |
| 2 | Binary Search the Index | `O(n log n)` | `O(n)` |
| 3 | Suffix Minimums, Rolling Max | `O(n)` | `O(n)` |

The code here is the last one, **Suffix Minimums, Rolling Max**.

## Key insights

- max(nums\[0..i\]) is a running maximum and min(nums\[i..n-1\]) is a running minimum from the right, so each side costs one pass, not n.
- The score is not monotonic: prefix max and suffix min both rise, so their difference can move either way. That rules out binary search.
- n is capped at 100, so the quadratic scan passes here - the linear sweep is what the 3904 constraints will demand.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
