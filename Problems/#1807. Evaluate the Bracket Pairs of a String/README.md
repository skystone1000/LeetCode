# 1807. Evaluate the Bracket Pairs of a String

**🟡&nbsp;Medium** · Array · Hash Table · String · [LeetCode ↗](https://leetcode.com/problems/evaluate-the-bracket-pairs-of-a-string/)

<a href="https://youtu.be/A3_KeeLTgiI"><img src="https://i.ytimg.com/vi/A3_KeeLTgiI/maxresdefault.jpg" alt="Watch the full explainer: Evaluate the Bracket Pairs of a String" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/A3_KeeLTgiI)** · **[▶ Watch the Short](https://youtu.be/svfsqvT8MCM)**

## The problem in short

Replace every bracketed key in a string with its value from a list of pairs, or with a question mark when that key is unknown.

## Code

**[C++](%231807.%20Evaluate%20the%20Bracket%20Pairs%20of%20a%20String.cpp)** · **[Java](%231807.%20Evaluate%20the%20Bracket%20Pairs%20of%20a%20String.java)** · **[Python](%231807.%20Evaluate%20the%20Bracket%20Pairs%20of%20a%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Search the Knowledge List | `O(n * m)` | `O(n)` |
| 2 | Hash the Knowledge, Then One Pass | `O(n + m)` | `O(n + m)` |

The code here is the last one, **Hash the Knowledge, Then One Pass**.

## Key insights

- The list of pairs is a dictionary written as an array, so turning it into a hash map before the scan is the whole optimisation.
- Because no bracket pair nests, one boolean is enough state: a character is either spelling a key or belongs to the answer.
- The unknown key needs no separate pass — a failed lookup is exactly the case that appends a question mark.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
