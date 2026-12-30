# 2333. Minimum Sum of Squared Difference

**🟡&nbsp;Medium** · Array · Binary Search · Greedy · Sorting · Heap (Priority Queue) · [LeetCode ↗](https://leetcode.com/problems/minimum-sum-of-squared-difference/)

<a href="https://youtu.be/41WRpKyvBz0"><img src="https://i.ytimg.com/vi/41WRpKyvBz0/maxresdefault.jpg" alt="Watch the full explainer: Minimum Sum of Squared Difference" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/41WRpKyvBz0)** · **[▶ Watch the Short](https://youtu.be/2OzGB1Wdnb0)**

## The problem in short

Spend k1 + k2 unit moves shrinking the gaps between two arrays to minimise the sum of squared gaps.

## Code

**[C++](%232333.%20Minimum%20Sum%20of%20Squared%20Difference.cpp)** · **[Java](%232333.%20Minimum%20Sum%20of%20Squared%20Difference.java)** · **[Python](%232333.%20Minimum%20Sum%20of%20Squared%20Difference.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Max Heap, One Move at a Time | `O((n + k) log n)` | `O(n)` |
| 2 | Binary Search the Ceiling | `O(n log M)` | `O(n)` |
| 3 | Bucket Gaps, Flatten Down | `O(n + M)` | `O(M)` |

The code here is the last one, **Bucket Gaps, Flatten Down**.

## Key insights

- A move on nums1 and a move on nums2 do the same thing to a gap, so k1 and k2 are one budget of k1 + k2 unit moves.
- Lowering a gap of g by one saves 2g - 1, which is largest for the largest gap, so every move belongs on whichever gap is currently biggest.
- Spending moves on the biggest gap levels the top of the gaps down to a common ceiling, so the answer depends only on how many gaps have each size, never on where they sit.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
