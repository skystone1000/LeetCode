# 2409. Count Days Spent Together

**🟢&nbsp;Easy** · Math · String · [LeetCode ↗](https://leetcode.com/problems/count-days-spent-together/)

<a href="https://youtu.be/FjTWkbIZtLQ"><img src="https://i.ytimg.com/vi/FjTWkbIZtLQ/maxresdefault.jpg" alt="Watch the full explainer: Count Days Spent Together" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/FjTWkbIZtLQ)** · **[▶ Watch the Short](https://youtu.be/MGbVlR1FDYQ)**

## The problem in short

Alice and Bob each stay in Rome for a range of dates. Count the days both of them are there.

## Code

**[C++](%232409.%20Count%20Days%20Spent%20Together.cpp)** · **[Java](%232409.%20Count%20Days%20Spent%20Together.java)** · **[Python](%232409.%20Count%20Days%20Spent%20Together.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Every Day | `O(365)` | `O(1)` |
| 2 | Overlap the Two Ranges | `O(1)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A date becomes one number: the days in every full month before it, plus the day itself.
- Two ranges overlap from the later start to the earlier end.
- Both ends are inclusive, so add one, and clamp a negative length to zero.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
