# 4050. Minimum Days to Score Exactly N Points

**🟡&nbsp;Medium** · Math · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/minimum-days-to-score-exactly-n-points/)

## The problem in short

A streak pays 1, then 2, then 3 points on consecutive days; a skip earns nothing and resets it. Reach exactly n in the fewest days.

## Code

**[C++](%234050.%20Minimum%20Days%20to%20Score%20Exactly%20N%20Points.cpp)** · **[Java](%234050.%20Minimum%20Days%20to%20Score%20Exactly%20N%20Points.java)** · **[Python](%234050.%20Minimum%20Days%20to%20Score%20Exactly%20N%20Points.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Search Every Day's Choice | `O(2^d)` | `O(d)` |
| 2 | Triangular Numbers as Coins | `O(n√n)` | `O(n)` |

The code here is the last one, **Triangular Numbers as Coins**.

## Key insights

- A streak of length L contributes the triangular number L(L+1)/2, so the reachable scores are sums of triangular numbers.
- Charging every streak one skip up front and subtracting a single day at the end is what turns 'skips between streaks' into a plain coin cost.
- Greedily taking the largest triangular number is wrong: 12 is best as 6+6 in 7 days, not 10+1+1 in 8.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
