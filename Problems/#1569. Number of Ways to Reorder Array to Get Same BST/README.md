# 1569. Number of Ways to Reorder Array to Get Same BST

**🔴&nbsp;Hard** · Array · Math · Divide and Conquer · Dynamic Programming · Tree · Union-Find · Binary Search Tree · Memoization · Combinatorics · Binary Tree · Fermat's Little Theorem · [LeetCode ↗](https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/)

<a href="https://youtu.be/GC-qheeQyOs"><img src="https://i.ytimg.com/vi/GC-qheeQyOs/maxresdefault.jpg" alt="Watch the full explainer: Number of Ways to Reorder Array to Get Same BST" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/GC-qheeQyOs)** · **[▶ Watch the Short](https://youtu.be/gkzGX1eApyM)**

## The problem in short

Insert nums into a BST one value at a time. Count the other orders of nums that build exactly the same tree, modulo 10^9 + 7.

## Code

**[C++](%231569.%20Number%20of%20Ways%20to%20Reorder%20Array%20to%20Get%20Same%20BST.cpp)** · **[Java](%231569.%20Number%20of%20Ways%20to%20Reorder%20Array%20to%20Get%20Same%20BST.java)** · **[Python](%231569.%20Number%20of%20Ways%20to%20Reorder%20Array%20to%20Get%20Same%20BST.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Order | `O(n! · n²)` | `O(n)` |
| 2 | Interleave the Two Halves | `O(n²)` | `O(n²)` |

Each file has every approach, in this order.

## Key insights

- The first value is always the root, so every order that builds the same tree starts with it.
- A value smaller than the root never meets a larger one, so each subtree keeps its own relative order while the two subtrees interleave freely.
- Seating a left half of size L among n - 1 positions is C(n - 1, L) ways, so ways(nums) = C(n - 1, L) · ways(left) · ways(right), and the answer subtracts the original order.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
