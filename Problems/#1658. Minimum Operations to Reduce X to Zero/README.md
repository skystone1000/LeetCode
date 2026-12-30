# 1658. Minimum Operations to Reduce X to Zero

**🟡&nbsp;Medium** · Array · Hash Table · Binary Search · Sliding Window · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/)

<a href="https://youtu.be/RqI1x-hEHZM"><img src="https://i.ytimg.com/vi/RqI1x-hEHZM/maxresdefault.jpg" alt="Watch the full explainer: Minimum Operations to Reduce X to Zero" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/RqI1x-hEHZM)** · **[▶ Watch the Short](https://youtu.be/UTVLR0gpY0M)**

## The problem in short

Take elements off either end until they sum to x. Find the fewest such takes, or report that no combination reaches x exactly.

## Code

**[C++](%231658.%20Minimum%20Operations%20to%20Reduce%20X%20to%20Zero.cpp)** · **[Java](%231658.%20Minimum%20Operations%20to%20Reduce%20X%20to%20Zero.java)** · **[Python](%231658.%20Minimum%20Operations%20to%20Reduce%20X%20to%20Zero.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Every Prefix Against Every Suffix | `O(n^2)` | `O(n)` |
| 2 | Longest Middle Window | `O(n)` | `O(1)` |

The code here is the last one, **Longest Middle Window**.

## Key insights

- Removing a prefix and a suffix is the same thing as keeping one contiguous block in the middle, so a question about the ends is really a question about a subarray.
- Minimising what you remove is maximising what you keep, and the kept block's sum is pinned to total minus x, which turns the search into one fixed target.
- Every value is at least one, so the window sum is monotone in both edges. That is what licenses a single sliding-window pass instead of a search.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
