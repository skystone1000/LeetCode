# 2295. Replace Elements in an Array

**🟡&nbsp;Medium** · Array · Hash Table · Simulation · [LeetCode ↗](https://leetcode.com/problems/replace-elements-in-an-array/)

<a href="https://youtu.be/N4g7JOeANPw"><img src="https://i.ytimg.com/vi/N4g7JOeANPw/maxresdefault.jpg" alt="Watch the full explainer: Replace Elements in an Array" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/N4g7JOeANPw)** · **[▶ Watch the Short](https://youtu.be/DG_psMwBFNc)**

## The problem in short

Apply each replacement in order, swapping an old value in the array for a new one, and return the final array.

## Code

**[C++](%232295.%20Replace%20Elements%20in%20an%20Array.cpp)** · **[Java](%232295.%20Replace%20Elements%20in%20an%20Array.java)** · **[Python](%232295.%20Replace%20Elements%20in%20an%20Array.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force | `O(n·m)` | `O(1)` |
| 2 | Value-to-Index Hash Map | `O(n + m)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Distinct values mean every value has exactly one index, so a map from value to index is exact.
- After each replacement the map entry must move from the old value to the new one, or a later operation finds a stale index.
- A value removed earlier can come back later, as 1 does in the first example.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
