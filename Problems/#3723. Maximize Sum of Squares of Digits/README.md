# 3723. Maximize Sum of Squares of Digits

**🟡&nbsp;Medium** · Math · Greedy · [LeetCode ↗](https://leetcode.com/problems/maximize-sum-of-squares-of-digits/)

<a href="https://youtu.be/JaO0WqrGVDo"><img src="https://i.ytimg.com/vi/JaO0WqrGVDo/maxresdefault.jpg" alt="Watch the full explainer: Maximize Sum of Squares of Digits" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/JaO0WqrGVDo)** · **[▶ Watch the Short](https://youtu.be/Bjv_BAr3sGU)**

## The problem in short

Build a number with exactly num digits that add up to sum, so that the squares of its digits add up to as much as possible.

## Code

**[C++](%233723.%20Maximize%20Sum%20of%20Squares%20of%20Digits.cpp)** · **[Java](%233723.%20Maximize%20Sum%20of%20Squares%20of%20Digits.java)** · **[Python](%233723.%20Maximize%20Sum%20of%20Squares%20of%20Digits.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Number | `O(10^num · num)` | `O(1)` |
| 2 | Fill Nines From the Left | `O(num)` | `O(1)` |

The code here is the last one, **Fill Nines From the Left**.

## Key insights

- Moving one unit from a digit b to a digit a, with a at least b, changes the score by 2(a - b) + 2, which is always positive, so balanced digits are never optimal.
- Repeating that move leaves every digit at 9 or 0 except at most one, so the multiset of digits is fixed: sum / 9 nines, the remainder, and zeros.
- Every order of those digits scores the same, so descending order gives the largest good integer and never starts with zero, because sum is at least 1.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
