# 3483. Unique 3-Digit Even Numbers

**🟢&nbsp;Easy** · Array · Hash Table · Recursion · Enumeration · [LeetCode ↗](https://leetcode.com/problems/unique-3-digit-even-numbers/)

## The problem in short

Count the distinct three-digit even numbers you can build from an array of digits, using each copy once and never leading with zero.

## Code

**[C++](%233483.%20Unique%203-Digit%20Even%20Numbers.cpp)** · **[Java](%233483.%20Unique%203-Digit%20Even%20Numbers.java)** · **[Python](%233483.%20Unique%203-Digit%20Even%20Numbers.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Index Triples With a Hash Set | `O(n^3)` | `O(n^3)` |
| 2 | Test Every Even Three-Digit Number | `O(1)` | `O(1)` |
| 3 | Count Digits, Then Enumerate Triples | `O(1)` | `O(1)` |

The code here is the last one, **Count Digits, Then Enumerate Triples**.

## Key insights

- A hash set whose only job is to remove duplicates you chose to create is a sign that the loops are enumerating the wrong thing.
- There are exactly 450 even three-digit numbers, and that ceiling does not move when the input grows, so walking all of them is constant work.
- Decrementing a count before descending and restoring it on the way out makes use-each-copy-once a property of the loops rather than a check you can forget.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
