# 3841. Palindromic Path Queries in a Tree

**🔴&nbsp;Hard** · Array · String · Divide and Conquer · Bit Manipulation · Tree · Depth-First Search · Binary Indexed Tree · Segment Tree · [LeetCode ↗](https://leetcode.com/problems/palindromic-path-queries-in-a-tree/)

<a href="https://youtu.be/zXIr8dt8BVE"><img src="https://i.ytimg.com/vi/zXIr8dt8BVE/maxresdefault.jpg" alt="Watch the full explainer: Palindromic Path Queries in a Tree" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/zXIr8dt8BVE)** · **[▶ Watch the Short](https://youtu.be/Q1O_j3ENvyA)**

## The problem in short

Can a tree path's letters form a palindrome?

## Code

**[C++](%233841.%20Palindromic%20Path%20Queries%20in%20a%20Tree.cpp)** · **[Java](%233841.%20Palindromic%20Path%20Queries%20in%20a%20Tree.java)** · **[Python](%233841.%20Palindromic%20Path%20Queries%20in%20a%20Tree.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Walk Each Path | `O(n * q)` | `O(n)` |
| 2 | Root Masks With a Segment Tree | `O((n + q) log n)` | `O(n log n)` |

Each file has every approach, in this order.

## Key insights

- A string can be rearranged into a palindrome exactly when at most one letter appears an odd number of times.
- Odd and even counts are bits: XOR a letter in to flip its bit, and a letter seen twice cancels.
- mask(u) ^ mask(v) cancels everything above the lowest common ancestor, including the ancestor itself, so its letter is added back.
- Changing one letter flips the mask of its whole subtree, and in depth-first order a subtree is one block of positions.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
