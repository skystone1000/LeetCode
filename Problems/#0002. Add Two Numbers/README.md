# 2. Add Two Numbers

**🟡&nbsp;Medium** · Linked List · Math · Recursion · [LeetCode ↗](https://leetcode.com/problems/add-two-numbers/)

## The problem in short

Two linked lists hold numbers digit by digit, ones digit first. Return their sum as a linked list in the same order.

## Code

**[C++](%230002.%20Add%20Two%20Numbers.cpp)** · **[Java](%230002.%20Add%20Two%20Numbers.java)** · **[Python](%230002.%20Add%20Two%20Numbers.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Copy the Digits Into Arrays | `O(n + m)` | `O(n + m)` |
| 2 | One Pass With a Carry | `O(max(n, m))` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Reverse order puts the ones digit first, which is exactly where paper addition starts, so the lists can be added as they are read.
- Each step writes sum % 10 as a node and carries sum / 10, and the carry is never more than 1.
- The loop runs while either list or the carry is left, which handles lists of different lengths and a final carry like 9 + 1 in one place.

## Older solution

Solved before the videos, and kept as it was.

- [#0002 Add Two Numbers.cpp](old/%230002%20Add%20Two%20Numbers.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
