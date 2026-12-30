# 22. Generate Parentheses

**🟡&nbsp;Medium** · String · Dynamic Programming · Backtracking · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/generate-parentheses/)

<a href="https://youtu.be/7Et7ydustP4"><img src="https://i.ytimg.com/vi/7Et7ydustP4/maxresdefault.jpg" alt="Watch the full explainer: Generate Parentheses" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/7Et7ydustP4)** · **[▶ Watch the Short](https://youtu.be/vpmQ31q-d8M)**

## The problem in short

Given a number of bracket pairs, produce every string of that many pairs in which the brackets nest correctly.

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Build Every String, Then Test It | `O(2^(2n) * n)` | `O(n)` |
| 2 | Compose From Smaller Answers | `O(4^n / sqrt(n))` | `O(4^n / sqrt(n))` |
| 3 | Backtrack With Two Counters | `O(4^n / sqrt(n))` | `O(n)` |

These are the approaches in the video. The code here is my older solution, below.

## Key insights

- Being well-formed is a property of every prefix, not just of the whole string: no prefix may close more brackets than it opened, and the final balance must be zero. That is what makes the rule enforceable while building instead of afterwards.
- Two counters carry everything the recursion needs, so the partial string is never re-examined once a character is written to it.
- The number of answers is a Catalan number, so the output by itself is about four to the power of the pair count divided by its square root. No method can beat that, which means the only waste available to remove is the invalid strings.

## Older solution

Solved before the videos, and kept as it was.

- [#0022 Generate Parentheses.cpp](old/%230022%20Generate%20Parentheses.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
