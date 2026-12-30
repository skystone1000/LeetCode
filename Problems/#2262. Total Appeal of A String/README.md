# 2262. Total Appeal of A String

**🔴&nbsp;Hard** · Hash Table · String · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/total-appeal-of-a-string/)

<a href="https://youtu.be/M6grb-9JRD4"><img src="https://i.ytimg.com/vi/M6grb-9JRD4/maxresdefault.jpg" alt="Watch the full explainer: Total Appeal of A String" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/M6grb-9JRD4)** · **[▶ Watch the Short](https://youtu.be/T_MRRxbkyck)**

## The problem in short

Add up, over every substring of s, how many different characters that substring contains.

## Code

**[C++](%232262.%20Total%20Appeal%20of%20A%20String.cpp)** · **[Java](%232262.%20Total%20Appeal%20of%20A%20String.java)** · **[Python](%232262.%20Total%20Appeal%20of%20A%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Grow Every Substring | `O(n^2)` | `O(1)` |
| 2 | Running Sum by End | `O(n)` | `O(1)` |
| 3 | Count Each Character's Share | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Count how many substrings each character counts in, instead of the distinct characters of each substring.
- A repeated character is credited only to its first copy inside a substring, so no substring counts it twice.
- Index i is that first copy for (i - last) starts and (n - i) ends, so the answer is one pass with a last-seen array.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
