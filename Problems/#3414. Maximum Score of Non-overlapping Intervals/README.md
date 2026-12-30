# 3414. Maximum Score of Non-overlapping Intervals

**🔴&nbsp;Hard** · Array · Binary Search · Dynamic Programming · Sorting · [LeetCode ↗](https://leetcode.com/problems/maximum-score-of-non-overlapping-intervals/)

## The problem in short

Pick up to four non-overlapping intervals maximizing total weight, then return the lexicographically smallest index array achieving that maximum score.

## Code

**[C++](%233414.%20Maximum%20Score%20of%20Non-overlapping%20Intervals.cpp)** · **[Java](%233414.%20Maximum%20Score%20of%20Non-overlapping%20Intervals.java)** · **[Python](%233414.%20Maximum%20Score%20of%20Non-overlapping%20Intervals.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force over Every Subset | `O(n^4)` | `O(1)` |
| 2 | Sort by End, Linear-Scan DP | `O(n^2)` | `O(n)` |
| 3 | Sort by End, Binary-Search DP | `O(n log n)` | `O(n)` |

The code here is the last one, **Sort by End, Binary-Search DP**.

## Key insights

- Every weight is positive, so the DP never has to break a tie between different-sized picks — only between equal-sized ones.
- Binary search only replaces the predecessor scan; the four-slot budget is what turns interval scheduling into a five-column DP instead of a single number.
- The lexicographically smallest tie is broken by rerunning the same score DP on a shrinking pool of still-compatible intervals, once per chosen index, not by a single global reconstruction pass.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
