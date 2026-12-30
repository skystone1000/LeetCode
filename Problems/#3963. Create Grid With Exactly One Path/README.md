# 3963. Create Grid With Exactly One Path

**🟢&nbsp;Easy** · Array · String · Matrix · [LeetCode ↗](https://leetcode.com/problems/create-grid-with-exactly-one-path/)

<a href="https://youtu.be/FEPsE6ZPKhA"><img src="https://i.ytimg.com/vi/FEPsE6ZPKhA/maxresdefault.jpg" alt="Watch the full explainer: Create Grid With Exactly One Path" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/FEPsE6ZPKhA)** · **[▶ Watch the Short](https://youtu.be/Di3aIpej3X4)**

## The problem in short

Given m and n, build an m by n grid of free cells and walls with exactly one right-and-down path from the top-left to the bottom-right.

## Code

**[C++](%233963.%20Create%20Grid%20With%20Exactly%20One%20Path.cpp)** · **[Java](%233963.%20Create%20Grid%20With%20Exactly%20One%20Path.java)** · **[Python](%233963.%20Create%20Grid%20With%20Exactly%20One%20Path.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Staircase, Like the Examples | `O(m * n)` | `O(m * n)` |
| 2 | Top Row, Then Right Column | `O(m * n)` | `O(m * n)` |

Each file has every approach, in this order.

## Key insights

- If the only free cells are the path itself, there is exactly one path.
- The top row plus the right column is a right-and-down path for every m and n, including one row or one column.
- Any valid grid is accepted, so the answer does not have to match the sample output.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
