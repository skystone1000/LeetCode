# 678. Valid Parenthesis String

**🟡&nbsp;Medium** · String · Dynamic Programming · Stack · Greedy · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/valid-parenthesis-string/)

## The problem in short

A string of brackets with star wildcards that each read as an opener, a closer or nothing; say whether any reading balances.

## Code

**[C++](%230678.%20Valid%20Parenthesis%20String.cpp)** · **[Java](%230678.%20Valid%20Parenthesis%20String.java)** · **[Python](%230678.%20Valid%20Parenthesis%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Star | `O(3^n)` | `O(n)` |
| 2 | Reachable Open Counts | `O(n^2)` | `O(n)` |
| 3 | Two Stacks of Indices | `O(n)` | `O(n)` |
| 4 | The Range of Open Counts | `O(n)` | `O(1)` |

The code here is the last one, **The Range of Open Counts**.

## Key insights

- A stack cannot decide a star when it meets one, because whether that star should open or close depends on characters it has not read yet, and the only thing a prefix really needs to carry forward is how many brackets are still open.
- The set of open counts reachable after any prefix is always one unbroken run of integers, which is why its two ends carry every bit of information the whole set does and the quadratic table collapses into two counters.
- The two ends need different treatment and that asymmetry is the whole trick: a high end below zero means more closers than any reading could match, so the answer is already false, while a low end below zero only means a star was spent too eagerly and is clamped back to zero.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
