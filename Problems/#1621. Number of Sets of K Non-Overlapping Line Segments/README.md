# 1621. Number of Sets of K Non-Overlapping Line Segments

**🟡&nbsp;Medium** · Math · Dynamic Programming · Combinatorics · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/number-of-sets-of-k-non-overlapping-line-segments/)

<a href="https://youtu.be/FikCSy-S6VE"><img src="https://i.ytimg.com/vi/FikCSy-S6VE/maxresdefault.jpg" alt="Watch the full explainer: Number of Sets of K Non-Overlapping Line Segments" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/FikCSy-S6VE)** · **[▶ Watch the Short](https://youtu.be/2l_S_q2Sg7U)**

## The problem in short

Count how many ways exactly k non-overlapping segments can be drawn over n points on a line, modulo one billion seven.

## Code

**[C++](%231621.%20Number%20of%20Sets%20of%20K%20Non-Overlapping%20Line%20Segments.cpp)** · **[Java](%231621.%20Number%20of%20Sets%20of%20K%20Non-Overlapping%20Line%20Segments.java)** · **[Python](%231621.%20Number%20of%20Sets%20of%20K%20Non-Overlapping%20Line%20Segments.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force: Enumerate Every Set | `O(n^(2k))` | `O(k)` |
| 2 | Dynamic Programming with an Open Flag | `O(n*k)` | `O(k)` |
| 3 | One Binomial: C(n + k - 1, 2k) | `O(k)` | `O(1)` |

The code here is the last one, **One Binomial: C(n + k - 1, 2k)**.

## Key insights

- Segments may share an endpoint, which is exactly what stops a naive stars-and-bars count from working.
- Giving each segment one extra slot separates every shared endpoint, turning a layout into 2k strictly increasing values out of n + k - 1.
- A prime modulus means division is one modular exponentiation, so no factorial table is needed at all.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
