# 1992. Find All Groups of Farmland

**🟡&nbsp;Medium** · Array · Depth-First Search · Breadth-First Search · Matrix · [LeetCode ↗](https://leetcode.com/problems/find-all-groups-of-farmland/)

<a href="https://youtu.be/eQZPRQbOcvA"><img src="https://i.ytimg.com/vi/eQZPRQbOcvA/maxresdefault.jpg" alt="Watch the full explainer: Find All Groups of Farmland" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/eQZPRQbOcvA)** · **[▶ Watch the Short](https://youtu.be/kxofCl3-iv8)**

## The problem in short

Find every rectangle of 1s in a 0/1 grid and return each one's top-left and bottom-right corners.

## Code

**[C++](%231992.%20Find%20All%20Groups%20of%20Farmland.cpp)** · **[Java](%231992.%20Find%20All%20Groups%20of%20Farmland.java)** · **[Python](%231992.%20Find%20All%20Groups%20of%20Farmland.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Flood Fill Each Group | `O(m·n)` | `O(m·n)` |
| 2 | Walk From Each Top-Left Corner | `O(m·n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Because every group is a rectangle, its top-left corner is the only farm cell with no farmland above it or to its left.
- From a corner, one walk down and one walk right find the opposite corner.
- No visited marks and no stack are needed, so the extra space is constant.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
