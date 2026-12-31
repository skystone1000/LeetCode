# 1791. Find Center of Star Graph

**🟢&nbsp;Easy** · Graph Theory · [LeetCode ↗](https://leetcode.com/problems/find-center-of-star-graph/)

<a href="https://youtu.be/ygqAP99fplE"><img src="https://i.ytimg.com/vi/ygqAP99fplE/maxresdefault.jpg" alt="Watch the Short: Find Center of Star Graph" width="560"></a>

**[▶ Watch the Short](https://youtu.be/ygqAP99fplE)**

## The problem in short

A star graph has one center joined to every other node. Given its edges, return that center node.

## Code

**[C++](%231791.%20Find%20Center%20of%20Star%20Graph.cpp)** · **[Java](%231791.%20Find%20Center%20of%20Star%20Graph.java)** · **[Python](%231791.%20Find%20Center%20of%20Star%20Graph.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Count Every Degree | `O(n)` | `O(n)` |
| 2 | Compare the First Two Edges | `O(1)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The center is an end of every edge, so any two edges share exactly the center.
- Every other node touches one edge, so two edges can never share a leaf.
- Checking one end of the first edge against the second edge is enough; no counts are needed.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
