# 1796. Second Largest Digit in a String

**🟢&nbsp;Easy** · Hash Table · String · [LeetCode ↗](https://leetcode.com/problems/second-largest-digit-in-a-string/)

## The problem in short

Find the second largest digit in a string of lowercase characters and digits, or return -1 if there is none.

## Code

**[C++](%231796.%20Second%20Largest%20Digit%20in%20a%20String.cpp)** · **[Java](%231796.%20Second%20Largest%20Digit%20in%20a%20String.java)** · **[Python](%231796.%20Second%20Largest%20Digit%20in%20a%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Sort the Digits | `O(n log n)` | `O(n)` |
| 2 | Track the Top Two | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Only the two largest distinct digits matter, so two variables replace the whole list.
- A digit equal to first must not move into second, or a repeated top digit would count twice.
- Starting both at -1 returns -1 on its own when s has fewer than two distinct digits.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
