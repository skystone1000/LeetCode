# 1202. Smallest String With Swaps

**🟡&nbsp;Medium** · Array · Hash Table · String · Depth-First Search · Breadth-First Search · Union-Find · Sorting · [LeetCode ↗](https://leetcode.com/problems/smallest-string-with-swaps/)

<a href="https://youtu.be/uUGvuEqBDRg"><img src="https://i.ytimg.com/vi/uUGvuEqBDRg/maxresdefault.jpg" alt="Watch the full explainer: Smallest String With Swaps" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/uUGvuEqBDRg)** · **[▶ Watch the Short](https://youtu.be/Wc5FMOulXfU)**

## The problem in short

Some index pairs can swap their letters any number of times. Return the smallest string, in dictionary order, those swaps can reach.

## Code

**[C++](%231202.%20Smallest%20String%20With%20Swaps.cpp)** · **[Java](%231202.%20Smallest%20String%20With%20Swaps.java)** · **[Python](%231202.%20Smallest%20String%20With%20Swaps.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | DFS Components | `O(n log n + m)` | `O(n + m)` |
| 2 | Union-Find | `O((n + m) log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Swaps chain together, so letters can reach any order inside a connected group of indices.
- Inside one group the best you can do is lay its letters out in sorted order.
- Union-find builds the groups pair by pair without storing a graph.

## Older solution

Solved before the videos, and kept as it was.

- [#1202. Smallest String With Swaps.cpp](old/%231202.%20Smallest%20String%20With%20Swaps.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
