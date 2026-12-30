# 2567. Minimum Score by Changing Two Elements

**🟡&nbsp;Medium** · Array · Greedy · Sorting · [LeetCode ↗](https://leetcode.com/problems/minimum-score-by-changing-two-elements/)

<a href="https://youtu.be/UlzFBHkTstI"><img src="https://i.ytimg.com/vi/UlzFBHkTstI/maxresdefault.jpg" alt="Watch the full explainer: Minimum Score by Changing Two Elements" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/UlzFBHkTstI)** · **[▶ Watch the Short](https://youtu.be/S6rOzKvTIrc)**

## The problem in short

Change any two numbers so that the largest gap plus the smallest gap between numbers in the array is as small as possible.

## Code

**[C++](%232567.%20Minimum%20Score%20by%20Changing%20Two%20Elements.cpp)** · **[Java](%232567.%20Minimum%20Score%20by%20Changing%20Two%20Elements.java)** · **[Python](%232567.%20Minimum%20Score%20by%20Changing%20Two%20Elements.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Pair | `O(n³)` | `O(1)` |
| 2 | Sort and Trim the Ends | `O(n log n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Setting both changed numbers equal to a kept number makes the low score 0 for free.
- After sorting, only the two ends decide the high score, so the changes go to the ends.
- That leaves three options: the two smallest, the two largest, or one at each end.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
