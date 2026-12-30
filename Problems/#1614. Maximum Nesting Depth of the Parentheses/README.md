# 1614. Maximum Nesting Depth of the Parentheses

**🟢&nbsp;Easy** · String · Stack · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/)

## The problem in short

Return the largest number of round brackets that are open at the same time anywhere in a valid expression string.

## Code

**[C++](%231614.%20Maximum%20Nesting%20Depth%20of%20the%20Parentheses.cpp)** · **[Java](%231614.%20Maximum%20Nesting%20Depth%20of%20the%20Parentheses.java)** · **[Python](%231614.%20Maximum%20Nesting%20Depth%20of%20the%20Parentheses.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Recount Every Prefix | `O(n^2)` | `O(1)` |
| 2 | Stack of Open Brackets | `O(n)` | `O(n)` |
| 3 | One Running Counter | `O(n)` | `O(1)` |

The code here is the last one, **One Running Counter**.

## Key insights

- The depth of a character is just the opening brackets before it minus the closing ones, which makes depth a running total rather than a search.
- A stack whose entries are all identical carries no information beyond its height, so the height can replace it outright.
- The guarantee that the string is valid is what removes every check: the counter can never drop below zero, and the answer is simply its peak.

## Older solution

Solved before the videos, and kept as it was.

- [#1614. Maximum Nesting Depth of the Parentheses.cpp](old/%231614.%20Maximum%20Nesting%20Depth%20of%20the%20Parentheses.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
