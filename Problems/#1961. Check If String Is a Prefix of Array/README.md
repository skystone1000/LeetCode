# 1961. Check If String Is a Prefix of Array

**🟢&nbsp;Easy** · Array · Two Pointers · String · [LeetCode ↗](https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/)

## The problem in short

Decide whether gluing the first k words together, for some k of at least one, spells exactly the string s.

## Code

**[C++](%231961.%20Check%20If%20String%20Is%20a%20Prefix%20of%20Array.cpp)** · **[Java](%231961.%20Check%20If%20String%20Is%20a%20Prefix%20of%20Array.java)** · **[Python](%231961.%20Check%20If%20String%20Is%20a%20Prefix%20of%20Array.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Build Each Prefix | `O(m · n)` | `O(n)` |
| 2 | One Pointer Through s | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A prefix string must end exactly where a word ends, never in the middle of one.
- One position in s is enough: each word only has to match the next few characters.
- Each character of s is read at most once: O(n) time, O(1) space, where n is the length of s.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
