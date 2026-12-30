# 1203. Sort Items by Groups Respecting Dependencies

**🔴&nbsp;Hard** · Depth-First Search · Breadth-First Search · Graph Theory · Topological Sort · Directed Acyclic Graph · [LeetCode ↗](https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/)

## The problem in short

Order n items so every beforeItems rule holds and items of the same group sit next to each other, or return an empty list.

## Code

**[C++](%231203.%20Sort%20Items%20by%20Groups%20Respecting%20Dependencies.cpp)** · **[Java](%231203.%20Sort%20Items%20by%20Groups%20Respecting%20Dependencies.java)** · **[Python](%231203.%20Sort%20Items%20by%20Groups%20Respecting%20Dependencies.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | DFS Topological Sort | `O(n + m + E)` | `O(n + m + E)` |
| 2 | Kahn's Two Sorts | `O(n + m + E)` | `O(n + m + E)` |

Each file has every approach, in this order.

## Key insights

- An item with no group can be given a group of its own, so every item belongs to exactly one group.
- Two topological sorts are needed: one keeps the item rules, the other keeps whole groups in a valid order.
- Placing items group by group in item order keeps both orders at once, and a cycle in either graph means no answer.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
