# 3505. Minimum Operations to Make Elements Within K Subarrays Equal

**🔴&nbsp;Hard** · Array · Hash Table · Math · Dynamic Programming · Sliding Window · Heap (Priority Queue) · [LeetCode ↗](https://leetcode.com/problems/minimum-operations-to-make-elements-within-k-subarrays-equal/)

<a href="https://youtu.be/i-p8Qp9XiC4"><img src="https://i.ytimg.com/vi/i-p8Qp9XiC4/maxresdefault.jpg" alt="Watch the full explainer: Minimum Operations to Make Elements Within K Subarrays Equal" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/i-p8Qp9XiC4)** · **[▶ Watch the Short](https://youtu.be/MEqUmvCnj1Y)**

## The problem in short

Each operation moves one value up or down by 1. Find the fewest operations that make k separate windows of length x, each all one value.

## Code

**[C++](%233505.%20Minimum%20Operations%20to%20Make%20Elements%20Within%20K%20Subarrays%20Equal.cpp)** · **[Java](%233505.%20Minimum%20Operations%20to%20Make%20Elements%20Within%20K%20Subarrays%20Equal.java)** · **[Python](%233505.%20Minimum%20Operations%20to%20Make%20Elements%20Within%20K%20Subarrays%20Equal.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Sort Every Window | `O(n · x log x + n · k)` | `O(n · k)` |
| 2 | Two Sorted Halves, Then DP | `O(n log x + n · k)` | `O(n · k)` |

Each file has every approach, in this order.

## Key insights

- Flattening a window to its median costs the least, because moving the target past the middle adds more distance than it saves.
- With the window split into a lower and an upper sorted half, the median is the top of the lower half and the cost comes from the two sums.
- Picking k non-overlapping windows is a DP: for each prefix, either skip the last value or end a window on it.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
