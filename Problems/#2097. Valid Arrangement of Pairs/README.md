# 2097. Valid Arrangement of Pairs

**🔴&nbsp;Hard** · Array · Depth-First Search · Graph Theory · Eulerian Circuit · Eulerian Path · Semi-Eulerian Graph · [LeetCode ↗](https://leetcode.com/problems/valid-arrangement-of-pairs/)

<a href="https://youtu.be/wQfBh6kM2oc"><img src="https://i.ytimg.com/vi/wQfBh6kM2oc/maxresdefault.jpg" alt="Watch the full explainer: Valid Arrangement of Pairs" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/wQfBh6kM2oc)** · **[▶ Watch the Short](https://youtu.be/NuPcZNrLnlo)**

## The problem in short

Order the pairs so every pair starts where the one before it ended, using each pair exactly once.

## Code

**[C++](%232097.%20Valid%20Arrangement%20of%20Pairs.cpp)** · **[Java](%232097.%20Valid%20Arrangement%20of%20Pairs.java)** · **[Python](%232097.%20Valid%20Arrangement%20of%20Pairs.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Backtracking | `O(n!)` | `O(n)` |
| 2 | Hierholzer's Walk | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Seeing each pair as an arrow turns the task into a path that uses every arrow once: an Euler path.
- The path must start at the node whose arrows out exceed its arrows in by one, or anywhere if every node is balanced.
- A node is added to the path only when it has no unused arrows left, so the path comes out backwards and dead ends land in the right place.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
