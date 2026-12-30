# 3882. Minimum XOR Path in a Grid

**🟡&nbsp;Medium** · Array · Dynamic Programming · Bit Manipulation · Matrix · [LeetCode ↗](https://leetcode.com/problems/minimum-xor-path-in-a-grid/)

<a href="https://youtu.be/aUkNM5HK7Yo"><img src="https://i.ytimg.com/vi/aUkNM5HK7Yo/maxresdefault.jpg" alt="Watch the full explainer: Minimum XOR Path in a Grid" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/aUkNM5HK7Yo)** · **[▶ Watch the Short](https://youtu.be/5Z22jlvzbWo)**

## The problem in short

Move right or down from the top-left to the bottom-right of a grid, and return the smallest XOR of the cells along any path.

## Code

**[C++](%233882.%20Minimum%20XOR%20Path%20in%20a%20Grid.cpp)** · **[Java](%233882.%20Minimum%20XOR%20Path%20in%20a%20Grid.java)** · **[Python](%233882.%20Minimum%20XOR%20Path%20in%20a%20Grid.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Path | `O(2^(m+n))` | `O(m + n)` |
| 2 | Reachable XOR Sets | `O(m * n * 1024)` | `O(n * 1024)` |

Each file has every approach, in this order.

## Key insights

- Keeping only the smallest XOR per cell fails, because a larger value can cancel down to a smaller one later.
- Every value is below 1024, so the set of XORs a cell can reach never holds more than 1024 entries.
- The set for a cell is the union of the sets above and to the left, each XORed with the cell's value.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
