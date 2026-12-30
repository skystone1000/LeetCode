# 2060. Check if an Original String Exists Given Two Encoded Strings

**🔴&nbsp;Hard** · String · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/)

<a href="https://youtu.be/NyxSCs_5N1E"><img src="https://i.ytimg.com/vi/NyxSCs_5N1E/maxresdefault.jpg" alt="Watch the full explainer: Check if an Original String Exists Given Two Encoded Strings" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/NyxSCs_5N1E)** · **[▶ Watch the Short](https://youtu.be/IzKwP3kRb8Y)**

## The problem in short

Digits stand for that many hidden letters. Can one original string encode to both?

## Code

**[C++](%232060.%20Check%20if%20an%20Original%20String%20Exists%20Given%20Two%20Encoded%20Strings.cpp)** · **[Java](%232060.%20Check%20if%20an%20Original%20String%20Exists%20Given%20Two%20Encoded%20Strings.java)** · **[Python](%232060.%20Check%20if%20an%20Original%20String%20Exists%20Given%20Two%20Encoded%20Strings.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Walk Both Strings | `O(3^(m+n))` | `O(m + n)` |
| 2 | Remember Each State | `O(m·n·d)` | `O(m·n·d)` |
| 3 | Table of Reachable Gaps | `O(m·n·d)` | `O(m·n·d)` |

Each file has every approach, in this order.

## Key insights

- Track one number, the gap: how many more letters one string has written than the other.
- A digit run tries every number it can spell; a letter is covered by the other side's hidden letters or must match when the gap is 0.
- The gap never leaves ±999, so there are only m·n·2000 states: memoize them, or push them forward in a table.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
