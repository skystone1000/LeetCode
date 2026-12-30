# 2267. Check if There Is a Valid Parentheses String Path

**🔴&nbsp;Hard** · Array · Dynamic Programming · Matrix · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/check-if-there-is-a-valid-parentheses-string-path/)

<a href="https://youtu.be/YcvEIAz5Gic"><img src="https://i.ytimg.com/vi/YcvEIAz5Gic/maxresdefault.jpg" alt="Watch the full explainer: Check if There Is a Valid Parentheses String Path" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/YcvEIAz5Gic)** · **[▶ Watch the Short](https://youtu.be/ZFg3MmXWi2s)**

## The problem in short

Decide whether any down-right path across a grid of parentheses, corner to corner, spells a balanced bracket string.

## Code

**[C++](%232267.%20Check%20if%20There%20Is%20a%20Valid%20Parentheses%20String%20Path.cpp)** · **[Java](%232267.%20Check%20if%20There%20Is%20a%20Valid%20Parentheses%20String%20Path.java)** · **[Python](%232267.%20Check%20if%20There%20Is%20a%20Valid%20Parentheses%20String%20Path.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Path | `O(C(m + n - 2, m - 1) * (m + n))` | `O(m + n)` |
| 2 | Memoize (row, column, balance) | `O(m * n * (m + n))` | `O(m * n * (m + n))` |
| 3 | One Bitset per Cell | `O(m * n * (m + n))` | `O(n * (m + n))` |

The code here is the last one, **One Bitset per Cell**.

## Key insights

- A path always visits m + n minus one cells, so whenever m + n is even the length is odd and no path can possibly balance.
- At a cell the only thing worth remembering is the set of running balances a path could hold there, never which path produced them.
- That set is a bitmask: an open bracket shifts it left, a close bracket shifts it right, and negative balances fall off the end at no cost.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
