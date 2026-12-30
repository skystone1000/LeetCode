# 3727. Maximum Alternating Sum of Squares

**🟡&nbsp;Medium** · Array · Greedy · Sorting · [LeetCode ↗](https://leetcode.com/problems/maximum-alternating-sum-of-squares/)

<a href="https://youtu.be/_4XGJ4s-q-c"><img src="https://i.ytimg.com/vi/_4XGJ4s-q-c/maxresdefault.jpg" alt="Watch the full explainer: Maximum Alternating Sum of Squares" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/_4XGJ4s-q-c)** · **[▶ Watch the Short](https://youtu.be/xuZJY_UwzFA)**

## The problem in short

Order the array however you like, then add and subtract its squares in turn. Find the largest score any order can reach.

## Code

**[C++](%233727.%20Maximum%20Alternating%20Sum%20of%20Squares.cpp)** · **[Java](%233727.%20Maximum%20Alternating%20Sum%20of%20Squares.java)** · **[Python](%233727.%20Maximum%20Alternating%20Sum%20of%20Squares.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Arrangement | `O(n! · n)` | `O(n)` |
| 2 | Sort the Squares, Split in Half | `O(n log n)` | `O(log n)` |

The code here is the last one, **Sort the Squares, Split in Half**.

## Key insights

- Squaring erases the sign, so a value and its negative are interchangeable; only the multiset of squares matters.
- Each square contributes plus or minus depending only on its slot, and an array of length n always has ceil(n/2) plus slots and floor(n/2) minus slots.
- Swapping a larger square out of a minus slot and a smaller one into it raises the score by twice their difference, so the smallest squares belong in the minus slots.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
