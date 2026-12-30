# 3970. Shortest Path With At Most K Consecutive Identical Characters

**🟡&nbsp;Medium** · String · Graph Theory · Heap (Priority Queue) · Shortest Path · [LeetCode ↗](https://leetcode.com/problems/shortest-path-with-at-most-k-consecutive-identical-characters/)

<a href="https://youtu.be/G_ArxpklLNY"><img src="https://i.ytimg.com/vi/G_ArxpklLNY/maxresdefault.jpg" alt="Watch the full explainer: Shortest Path With At Most K Consecutive Identical Characters" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/G_ArxpklLNY)** · **[▶ Watch the Short](https://youtu.be/C-qzjiX7ABQ)**

## The problem in short

Cheapest path from 0 to n - 1 where no label repeats more than k times in a row.

## Code

**[C++](%233970.%20Shortest%20Path%20With%20At%20Most%20K%20Consecutive%20Identical%20Characters.cpp)** · **[Java](%233970.%20Shortest%20Path%20With%20At%20Most%20K%20Consecutive%20Identical%20Characters.java)** · **[Python](%233970.%20Shortest%20Path%20With%20At%20Most%20K%20Consecutive%20Identical%20Characters.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Walk | `O((n·k)!)` | `O(n·k + E)` |
| 2 | Dijkstra Over Run States | `O(k·E log(k·E))` | `O(n·k + k·E)` |

Each file has every approach, in this order.

## Key insights

- Whether an edge is allowed depends on the run of identical labels so far, not only on the node.
- So a state is a node plus its run, at most k runs per node, and Dijkstra works on those states.
- Keeping one best cost per node fails: the cheapest arrival can end on a long run and get stuck.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
