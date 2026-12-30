# 1096. Brace Expansion II

**🔴&nbsp;Hard** · Hash Table · String · Backtracking · Stack · Breadth-First Search · Sorting · [LeetCode ↗](https://leetcode.com/problems/brace-expansion-ii/)

## The problem in short

Expand a brace grammar where commas mean alternatives and adjacency means concatenation, then return every distinct word it can spell, sorted.

## Code

**[C++](%231096.%20Brace%20Expansion%20II.cpp)** · **[Java](%231096.%20Brace%20Expansion%20II.java)** · **[Python](%231096.%20Brace%20Expansion%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Expand One Group at a Time | `O(2^n * n)` | `O(2^n * n)` |
| 2 | Evaluate Union and Product in One Pass | `O(W L log W)` | `O(W L)` |

The code here is the last one, **Evaluate Union and Product in One Pass**.

## Key insights

- Every expression is a union of alternatives, and every alternative is a product of factors, so two operations cover the whole grammar.
- Skipping a whole brace group in one jump means every comma you still see belongs to the level you are reading, and no depth bookkeeping survives the jump.
- Carrying sets rather than strings removes repeats the moment they appear, instead of at the very end.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
