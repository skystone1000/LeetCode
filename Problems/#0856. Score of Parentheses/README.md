# 856. Score of Parentheses

**🟡&nbsp;Medium** · String · Stack · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/score-of-parentheses/)

<a href="https://youtu.be/6to3h9OnZ8A"><img src="https://i.ytimg.com/vi/6to3h9OnZ8A/maxresdefault.jpg" alt="Watch the full explainer: Score of Parentheses" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/6to3h9OnZ8A)** · **[▶ Watch the Short](https://youtu.be/rBzdQpIrga0)**

## The problem in short

A balanced bracket string scored by three rules: a plain pair is one, neighbours add, and wrapping a group doubles it.

## Code

**[C++](%230856.%20Score%20of%20Parentheses.cpp)** · **[Java](%230856.%20Score%20of%20Parentheses.java)** · **[Python](%230856.%20Score%20of%20Parentheses.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Split and Recurse | `O(n^2)` | `O(n)` |
| 2 | A Stack of Partial Scores | `O(n)` | `O(n)` |
| 3 | Count the Cores by Depth | `O(n)` | `O(1)` |

The code here is the last one, **Count the Cores by Depth**.

## Key insights

- Only a bare pair of adjacent brackets ever scores anything; every other bracket in the string merely changes the depth at which some later pair will be counted.
- The doubling rule compounds once per enclosing bracket, so a pair at depth d is worth two to the power of d, which collapses the whole recursive definition into a single sum of powers of two.
- The stack of partial scores holds one number per open bracket, but that number is already determined by the depth, so a single depth counter carries everything the stack was carrying.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
