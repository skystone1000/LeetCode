# 4. Median of Two Sorted Arrays

**🔴&nbsp;Hard** · Array · Binary Search · Divide and Conquer · [LeetCode ↗](https://leetcode.com/problems/median-of-two-sorted-arrays/)

## The problem in short

Return the median of two sorted arrays taken together, in time logarithmic in their total length.

## Code

**[C++](%230004.%20Median%20of%20Two%20Sorted%20Arrays.cpp)** · **[Java](%230004.%20Median%20of%20Two%20Sorted%20Arrays.java)** · **[Python](%230004.%20Median%20of%20Two%20Sorted%20Arrays.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Merge, Then Take the Middle | `O(m + n)` | `O(m + n)` |
| 2 | Binary Search the Cut | `O(log min(m, n))` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The median splits all the numbers into a left half and a right half of equal size.
- Taking i numbers from the first array fixes j = half - i from the second.
- Only the four numbers beside the two cuts decide whether a cut is good.

## Older solution

Solved before the videos, and kept as it was.

- [#0004 Median of Two Sorted Arrays.cpp](old/%230004%20Median%20of%20Two%20Sorted%20Arrays.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
