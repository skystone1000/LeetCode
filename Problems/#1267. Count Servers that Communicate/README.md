# 1267. Count Servers that Communicate

**🟡&nbsp;Medium** · Array · Depth-First Search · Breadth-First Search · Union-Find · Matrix · Counting · [LeetCode ↗](https://leetcode.com/problems/count-servers-that-communicate/)

<a href="https://youtu.be/QBM4B2Z2FG4"><img src="https://i.ytimg.com/vi/QBM4B2Z2FG4/maxresdefault.jpg" alt="Watch the full explainer: Count Servers that Communicate" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/QBM4B2Z2FG4)** · **[▶ Watch the Short](https://youtu.be/MZexJ7DujNg)**

## The problem in short

A grid of servers. Count the servers that share a row or a column with at least one other server.

## Code

**[C++](%231267.%20Count%20Servers%20that%20Communicate.cpp)** · **[Java](%231267.%20Count%20Servers%20that%20Communicate.java)** · **[Python](%231267.%20Count%20Servers%20that%20Communicate.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Each Server's Row and Column | `O(m * n * (m + n))` | `O(1)` |
| 2 | Count Each Row and Column | `O(m * n)` | `O(m + n)` |

Each file has every approach, in this order.

## Key insights

- A server communicates exactly when its row or its column holds a second server.
- Counting each row and column once answers that question for every server.
- A server that shares both a row and a column is still counted only once.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
