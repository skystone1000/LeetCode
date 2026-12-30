# 20. Valid Parentheses

**🟢&nbsp;Easy** · String · Stack · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/valid-parentheses/)

<a href="https://youtu.be/BGPdirlZBpk"><img src="https://i.ytimg.com/vi/BGPdirlZBpk/maxresdefault.jpg" alt="Watch the full explainer: Valid Parentheses" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/BGPdirlZBpk)** · **[▶ Watch the Short](https://youtu.be/HyFf3xWnj0U)**

## The problem in short

Decide whether a string of round, square and curly brackets is properly nested: right type, right order, nothing left open.

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Delete Pairs Until Nothing Changes | `O(n^2)` | `O(n)` |
| 2 | Stack of Open Brackets | `O(n)` | `O(n)` |
| 3 | Push the Closer You Expect | `O(n)` | `O(n)` |

These are the approaches in the video. The code here is my older solution, below.

## Key insights

- A closing bracket can only ever pair with the most recent opener still waiting, so a stack is the definition of the problem rather than a choice of data structure.
- Three separate things make a string invalid: a closer whose type disagrees with the top, a closer arriving with nothing open at all, and openers still waiting when the string runs out.
- Pushing the closer an opener will need, rather than the opener itself, turns the type check into one equality and keeps the pairing table out of the hot path.

## Older solution

Solved before the videos, and kept as it was.

- [#0020 Valid Parentheses.cpp](old/%230020%20Valid%20Parentheses.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
