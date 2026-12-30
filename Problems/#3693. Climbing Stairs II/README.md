# 3693. Climbing Stairs II

**🟡&nbsp;Medium** · Array · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/climbing-stairs-ii/)

<a href="https://youtu.be/UxoUvpQyJcE"><img src="https://i.ytimg.com/vi/UxoUvpQyJcE/maxresdefault.jpg" alt="Watch the full explainer: Climbing Stairs II" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/UxoUvpQyJcE)** · **[▶ Watch the Short](https://youtu.be/U6tgcLXAzt8)**

## The problem in short

Climb from step 0 to step n, jumping 1, 2 or 3 steps. Each jump \\costs the landing step's price plus the jump length squared. Minimise the total.

## Code

**[C++](%233693.%20Climbing%20Stairs%20II.cpp)** · **[Java](%233693.%20Climbing%20Stairs%20II.java)** · **[Python](%233693.%20Climbing%20Stairs%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Path | `O(3^n)` | `O(n)` |
| 2 | Bottom-Up DP | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Step j can only be entered from one of the three steps just below it.
- Once the cheapest cost to each of those three is known, the cheapest cost to j is a minimum of three sums.
- The squared jump length makes long jumps expensive, so the best path often mixes short and long jumps.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
