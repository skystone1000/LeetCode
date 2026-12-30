# 1190. Reverse Substrings Between Each Pair of Parentheses

**🟡&nbsp;Medium** · String · Stack · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/reverse-substrings-between-each-pair-of-parentheses/)

<a href="https://youtu.be/A2cV1VYaqJk"><img src="https://i.ytimg.com/vi/A2cV1VYaqJk/maxresdefault.jpg" alt="Watch the full explainer: Reverse Substrings Between Each Pair of Parentheses" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/A2cV1VYaqJk)** · **[▶ Watch the Short](https://youtu.be/grTykpXziSQ)**

## The problem in short

Reverse the letters inside every pair of matching brackets, innermost first, and return the result with the brackets removed.

## Code

**[C++](%231190.%20Reverse%20Substrings%20Between%20Each%20Pair%20of%20Parentheses.cpp)** · **[Java](%231190.%20Reverse%20Substrings%20Between%20Each%20Pair%20of%20Parentheses.java)** · **[Python](%231190.%20Reverse%20Substrings%20Between%20Each%20Pair%20of%20Parentheses.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Rewrite the Innermost Pair | `O(n^2)` | `O(n)` |
| 2 | Stack of Partial Strings | `O(n^2)` | `O(n)` |
| 3 | Pair the Brackets, Then Walk | `O(n)` | `O(n)` |

The code here is the last one, **Pair the Brackets, Then Walk**.

## Key insights

- A bracket is not a character to print, it is an instruction to turn around, so nothing between brackets ever needs to be physically reversed.
- Matching every bracket to its partner is a single stack pass, and it turns the nesting into a lookup table the second pass can trust.
- Reversing text repeatedly is what costs quadratic time here, so the fix is to reverse the reading direction instead of the text.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
