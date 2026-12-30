# 835. Image Overlap

**🟡&nbsp;Medium** · Array · Matrix · [LeetCode ↗](https://leetcode.com/problems/image-overlap/)

## The problem in short

Slide one binary grid over another, any direction, no rotation. Return the largest number of positions where both grids hold a one.

## Code

**[C++](%230835.%20Image%20Overlap.cpp)** · **[Java](%230835.%20Image%20Overlap.java)** · **[Python](%230835.%20Image%20Overlap.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Slide Over Every Shift | `O(n^4)` | `O(1)` |
| 2 | Let Every Pair of Ones Vote | `O(k1 * k2)` | `O(n^2)` |

The code here is the last one, **Let Every Pair of Ones Vote**.

## Key insights

- A translation is fully described by one row offset and one column offset, so there are only (2n-1) squared candidates.
- A one in img1 and a one in img2 line up under exactly one shift, so every pair of ones is a vote for that shift.
- Counting votes costs ones times ones instead of cells times shifts, which is cheaper at every density and far cheaper when sparse.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
