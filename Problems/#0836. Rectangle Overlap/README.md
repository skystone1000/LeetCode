# 836. Rectangle Overlap

**🟢&nbsp;Easy** · Math · Geometry · [LeetCode ↗](https://leetcode.com/problems/rectangle-overlap/)

## The problem in short

Two axis-aligned rectangles, given by opposite corners. Return true when they share positive area; touching along an edge or at a corner does not count.

## Code

**[C++](%230836.%20Rectangle%20Overlap.cpp)** · **[Java](%230836.%20Rectangle%20Overlap.java)** · **[Python](%230836.%20Rectangle%20Overlap.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Count the Shared Unit Squares | `O(w * h)` | `O(1)` |
| 2 | Build the Intersection Rectangle | `O(1)` | `O(1)` |
| 3 | Two One-Dimensional Overlaps | `O(1)` | `O(1)` |

The code here is the last one, **Two One-Dimensional Overlaps**.

## Key insights

- An axis-aligned overlap separates cleanly: the rectangles overlap if and only if their x ranges overlap and their y ranges overlap.
- Two ranges overlap when each one starts strictly before the other ends, which is one comparison per range rather than a case analysis.
- Every comparison is strict because the problem asks for positive area, and a shared edge or corner has none.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
