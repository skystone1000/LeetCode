# 3904. Smallest Stable Index II

**🟡&nbsp;Medium** · Array · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/smallest-stable-index-ii/)

## The problem in short

The same problem as 3903, with nums.length raised from 100 to 100,000. The optimal solution from 3903 — a suffix-minimum array plus a rolling prefix maximum — is already O(n) and carries over unchanged. Only the quadratic scan stops working.

## Code

**[C++](%233904.%20Smallest%20Stable%20Index%20II.cpp)** · **[Java](%233904.%20Smallest%20Stable%20Index%20II.java)** · **[Python](%233904.%20Smallest%20Stable%20Index%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Recompute Both Ends | `O(n^2)` | `O(1)` |
| 2 | Both Ends Precomputed | `O(n)` | `O(n)` |
| 3 | Suffix Minimums, Rolling Max | `O(n)` | `O(n)` |

The code here is the last one, **Suffix Minimums, Rolling Max**.

## Key insights

- The statement is 3903's, word for word. Only nums.length moved: 100 to 100,000.
- 3903's optimal solution is already O(n), so it needs no change — only the brute force stops working.
- The score is not monotonic in i, so binary search is wrong at either size: \[0,5,0\] with k = 0 answers 0, and binary search returns -1.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
