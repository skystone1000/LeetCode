# 3665. Twisted Mirror Path Count

**🟡&nbsp;Medium** · Array · Dynamic Programming · Matrix · [LeetCode ↗](https://leetcode.com/problems/twisted-mirror-path-count/)

<a href="https://youtu.be/dkLxA_mPxFU"><img src="https://i.ytimg.com/vi/dkLxA_mPxFU/maxresdefault.jpg" alt="Watch the full explainer: Twisted Mirror Path Count" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/dkLxA_mPxFU)** · **[▶ Watch the Short](https://youtu.be/HBWWdCla730)**

## The problem in short

Count the right-and-down paths from the top-left to the bottom-right corner, where mirrors deflect moves and a bounce off the grid is invalid.

## Code

**[C++](%233665.%20Twisted%20Mirror%20Path%20Count.cpp)** · **[Java](%233665.%20Twisted%20Mirror%20Path%20Count.java)** · **[Python](%233665.%20Twisted%20Mirror%20Path%20Count.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate Every Path | `O(2^(m+n))` | `O(m + n)` |
| 2 | Two Counts per Cell | `O(m * n)` | `O(m * n)` |

Each file has every approach, in this order.

## Key insights

- A mirror passes on only the moves it turns, so a cell's count must remember which direction each arrival was moving.
- With two counts per cell, every cell depends only on the cell to its left and the cell above, so one row-by-row pass fills the table.
- A chain of mirrors needs no loop: each mirror in the chain hands its turned count to the next cell.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
