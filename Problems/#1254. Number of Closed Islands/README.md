# 1254. Number of Closed Islands

**🟡&nbsp;Medium** · Array · Depth-First Search · Breadth-First Search · Union-Find · Matrix · [LeetCode ↗](https://leetcode.com/problems/number-of-closed-islands/)

<a href="https://youtu.be/A-GnBzS9wcM"><img src="https://i.ytimg.com/vi/A-GnBzS9wcM/maxresdefault.jpg" alt="Watch the full explainer: Number of Closed Islands" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/A-GnBzS9wcM)** · **[▶ Watch the Short](https://youtu.be/dtunfmEQ5jY)**

## The problem in short

A grid of land and water. Count the islands that are walled in by water on every side.

## Code

**[C++](%231254.%20Number%20of%20Closed%20Islands.cpp)** · **[Java](%231254.%20Number%20of%20Closed%20Islands.java)** · **[Python](%231254.%20Number%20of%20Closed%20Islands.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Explore Each Island | `O(m * n)` | `O(m * n)` |
| 2 | Sink the Border, Then Count | `O(m * n)` | `O(m * n)` |

Each file has every approach, in this order.

## Key insights

- An island that touches the border cannot be closed, whatever its shape.
- Sink the border islands first, and every island left is closed.
- Sinking a counted island marks it visited, so it is never counted twice.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
