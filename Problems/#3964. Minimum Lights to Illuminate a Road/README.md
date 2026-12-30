# 3964. Minimum Lights to Illuminate a Road

**🟡&nbsp;Medium** · Array · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/)

<a href="https://youtu.be/pISHtQDLsl0"><img src="https://i.ytimg.com/vi/pISHtQDLsl0/maxresdefault.jpg" alt="Watch the full explainer: Minimum Lights to Illuminate a Road" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/pISHtQDLsl0)** · **[▶ Watch the Short](https://youtu.be/dbyzjVnPLw4)**

## The problem in short

Each bulb covers a range of the road. Add the fewest new bulbs, each covering three spots, so every position is lit.

## Code

**[C++](%233964.%20Minimum%20Lights%20to%20Illuminate%20a%20Road.cpp)** · **[Java](%233964.%20Minimum%20Lights%20to%20Illuminate%20a%20Road.java)** · **[Python](%233964.%20Minimum%20Lights%20to%20Illuminate%20a%20Road.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Paint Every Range | `O(n^2)` | `O(n)` |
| 2 | Difference Array and Greedy | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- A difference array marks every range in O(1) each, and one running sum reads off which positions are lit.
- The leftmost dark position must be lit by a bulb at most one step to its right, so putting it exactly there reaches furthest.
- Each added bulb covers three positions, so after placing one the scan can skip the next two.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
