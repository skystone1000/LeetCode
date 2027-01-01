# 2256. Minimum Average Difference

**🟡&nbsp;Medium** · Array · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/minimum-average-difference/)

<a href="https://youtu.be/H0rZUJFPEwM"><img src="https://i.ytimg.com/vi/H0rZUJFPEwM/maxresdefault.jpg" alt="Watch the full explainer: Minimum Average Difference" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/H0rZUJFPEwM)** · **[▶ Watch the Short](https://youtu.be/27QVGgx-Ez0)**

## The problem in short

At each index, compare the rounded-down average of the left part with the right part, and return the first index with the smallest gap.

## Code

**[C++](%232256.%20Minimum%20Average%20Difference.cpp)** · **[Java](%232256.%20Minimum%20Average%20Difference.java)** · **[Python](%232256.%20Minimum%20Average%20Difference.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force | `O(n²)` | `O(1)` |
| 2 | Running Prefix Sum | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The right sum never needs its own loop: it is the total minus the left sum.
- Sums reach 10^10, so they need 64-bit integers before dividing.
- A strict \< comparison keeps the smallest index when gaps tie.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
