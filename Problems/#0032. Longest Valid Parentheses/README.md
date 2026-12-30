# 32. Longest Valid Parentheses

**🔴&nbsp;Hard** · String · Dynamic Programming · Stack · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/longest-valid-parentheses/)

<a href="https://youtu.be/NTEcMYeV9N4"><img src="https://i.ytimg.com/vi/NTEcMYeV9N4/maxresdefault.jpg" alt="Watch the full explainer: Longest Valid Parentheses" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/NTEcMYeV9N4)** · **[▶ Watch the Short](https://youtu.be/ed8vuYA1owM)**

## The problem in short

Given a string of round brackets only, return the length of the longest contiguous stretch of it that is properly balanced.

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Test Every Substring | `O(n^2)` | `O(1)` |
| 2 | Stack of Boundaries | `O(n)` | `O(n)` |
| 3 | Longest Run Ending Here | `O(n)` | `O(n)` |
| 4 | Two Counters, Two Passes | `O(n)` | `O(1)` |

These are the approaches in the video. The code here is my older solution, below.

## Key insights

- A running balance can prove a span is valid but carries no position, and the question asks for a length, so the thing worth storing is where a run could have started rather than how many brackets are open.
- The index left on top of the stack after a pop is the last position that cannot belong to the current run, which is exactly why the distance to it is the run's length and why a minus one sentinel removes the special case at the front of the string.
- Counting alone still works if you sweep twice: a single left to right pass can never see a run that ends with openers to spare, and running the same count from the right with the tallies swapped covers precisely that gap in constant space.

## Older solution

Solved before the videos, and kept as it was.

- [#0032. Longest Valid Parentheses.cpp](old/%230032.%20Longest%20Valid%20Parentheses.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
