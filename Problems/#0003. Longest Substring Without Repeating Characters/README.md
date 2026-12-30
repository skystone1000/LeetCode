# 3. Longest Substring Without Repeating Characters

**🟡&nbsp;Medium** · Hash Table · String · Sliding Window · [LeetCode ↗](https://leetcode.com/problems/longest-substring-without-repeating-characters/)

## The problem in short

Find the length of the longest unbroken piece of s in which no character appears twice.

## Code

**[C++](%230003.%20Longest%20Substring%20Without%20Repeating%20Characters.cpp)** · **[Java](%230003.%20Longest%20Substring%20Without%20Repeating%20Characters.java)** · **[Python](%230003.%20Longest%20Substring%20Without%20Repeating%20Characters.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Grow From Every Start | `O(n²)` | `O(n)` |
| 2 | Sliding Window, Last Seen | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- A valid substring is a window with no repeats, so the answer is the widest such window.
- The right edge always moves forward, and the left edge only moves when a repeat lands inside the window.
- Storing each character's last index lets the left edge jump in one step, so one pass is enough.

## Older solution

Solved before the videos, and kept as it was.

- [#0003 Longest Substring Without Repeating Characters.cpp](old/%230003%20Longest%20Substring%20Without%20Repeating%20Characters.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
