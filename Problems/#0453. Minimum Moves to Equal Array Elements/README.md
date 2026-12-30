# 453. Minimum Moves to Equal Array Elements

**🟡&nbsp;Medium** · Array · Math · [LeetCode ↗](https://leetcode.com/problems/minimum-moves-to-equal-array-elements/)

<a href="https://youtu.be/AkgwbxDM2BI"><img src="https://i.ytimg.com/vi/AkgwbxDM2BI/maxresdefault.jpg" alt="Watch the full explainer: Minimum Moves to Equal Array Elements" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/AkgwbxDM2BI)** · **[▶ Watch the Short](https://youtu.be/-eRwsFAW9YA)**

## The problem in short

Each move adds one to all but one element. Return the fewest moves that make every element of the array equal.

## Code

**[C++](%230453.%20Minimum%20Moves%20to%20Equal%20Array%20Elements.cpp)** · **[Java](%230453.%20Minimum%20Moves%20to%20Equal%20Array%20Elements.java)** · **[Python](%230453.%20Minimum%20Moves%20to%20Equal%20Array%20Elements.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate the Moves | `O(n · k)` | `O(1)` |
| 2 | Sort, Then Sum the Gaps | `O(n log n)` | `O(1)` |
| 3 | Flip the Move | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Raising every value except one changes no gap among the raised values, and drops the one left out by one relative to the rest.
- So each move is the same as lowering a single value by one.
- Every value must come down to the smallest, so the answer is the sum of each value minus the smallest.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
