# 3530. Maximum Profit from Valid Topological Order in DAG

**🔴&nbsp;Hard** · Array · Dynamic Programming · Bit Manipulation · Graph Theory · Topological Sort · Bitmask · [LeetCode ↗](https://leetcode.com/problems/maximum-profit-from-valid-topological-order-in-dag/)

<a href="https://youtu.be/rGpjD6d5yww"><img src="https://i.ytimg.com/vi/rGpjD6d5yww/maxresdefault.jpg" alt="Watch the Short: Maximum Profit from Valid Topological Order in DAG" width="560"></a>

**[▶ Watch the Short](https://youtu.be/rGpjD6d5yww)**

## The problem in short

Order the nodes of a DAG so every edge points forward, making the sum of each score times its position as large as possible.

## Code

**[C++](%233530.%20Maximum%20Profit%20from%20Valid%20Topological%20Order%20in%20DAG.cpp)** · **[Java](%233530.%20Maximum%20Profit%20from%20Valid%20Topological%20Order%20in%20DAG.java)** · **[Python](%233530.%20Maximum%20Profit%20from%20Valid%20Topological%20Order%20in%20DAG.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Order | `O(n · n!)` | `O(n)` |
| 2 | Remember Each Placed Set | `O(n · 2^n)` | `O(2^n)` |
| 3 | Fill the Mask Table | `O(n · 2^n)` | `O(2^n)` |

Each file has every approach, in this order.

## Key insights

- Only the set of placed nodes matters, not the order they were placed in.
- The size of that set fixes the next position, so one mask is the whole state.
- A node can be added once its mask of parents sits inside the placed mask.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
