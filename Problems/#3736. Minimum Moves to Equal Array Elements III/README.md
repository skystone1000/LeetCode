# 3736. Minimum Moves to Equal Array Elements III

**🟢&nbsp;Easy** · Array · Math · [LeetCode ↗](https://leetcode.com/problems/minimum-moves-to-equal-array-elements-iii/)

<a href="https://youtu.be/x5jVo7SVUcs"><img src="https://i.ytimg.com/vi/x5jVo7SVUcs/maxresdefault.jpg" alt="Watch the full explainer: Minimum Moves to Equal Array Elements III" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/x5jVo7SVUcs)** · **[▶ Watch the Short](https://youtu.be/8v-WKYF0UhI)**

## The problem in short

Each move adds one to a single element. Return the fewest moves that make every element of the array equal.

## Code

**[C++](%233736.%20Minimum%20Moves%20to%20Equal%20Array%20Elements%20III.cpp)** · **[Java](%233736.%20Minimum%20Moves%20to%20Equal%20Array%20Elements%20III.java)** · **[Python](%233736.%20Minimum%20Moves%20to%20Equal%20Array%20Elements%20III.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate the Moves | `O(n · k)` | `O(1)` |
| 2 | Sort, Then Sum the Gaps | `O(n log n)` | `O(1)` |
| 3 | Lift to the Largest | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A move only ever raises a value, so no value can end below where it starts.
- So the final common value is at least the largest, and every step above it adds n more moves.
- The target is the largest, and the answer is the sum of the largest minus each value.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
