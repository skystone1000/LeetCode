# 2265. Count Nodes Equal to Average of Subtree

**🟡&nbsp;Medium** · Tree · Depth-First Search · Binary Tree · [LeetCode ↗](https://leetcode.com/problems/count-nodes-equal-to-average-of-subtree/)

## The problem in short

Count the nodes whose value equals the floor of the average of every value in the subtree rooted at that node.

## Code

**[C++](%232265.%20Count%20Nodes%20Equal%20to%20Average%20of%20Subtree.cpp)** · **[Java](%232265.%20Count%20Nodes%20Equal%20to%20Average%20of%20Subtree.java)** · **[Python](%232265.%20Count%20Nodes%20Equal%20to%20Average%20of%20Subtree.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Recompute Each Subtree | `O(n^2)` | `O(h)` |
| 2 | Memoize Totals, Then a Second Pass | `O(n)` | `O(n)` |
| 3 | One Post-Order Pass Returning a Pair | `O(n)` | `O(h)` |

The code here is the last one, **One Post-Order Pass Returning a Pair**.

## Key insights

- The whole fix is making the recursion return something. A void DFS forces every node to re-derive its subtree from scratch, which is O(n^2); returning {sum, count} means each node does constant work on top of what its children already handed it, which is O(n). Same traversal, same order, different return type.
- Post-order is what makes it legal. A node's answer depends only on its children's answers, so the children have to resolve first. Any problem shaped 'the answer at a node depends on its entire subtree' wants this shape, and the return value is whatever the parent needs to combine.
- The rounding is free and the arithmetic is safe. Node.val is at least 0, so every subtree sum is non-negative and C++ and Java integer division already IS the floor the statement asks for. With at most 1000 nodes of at most 1000 each, the largest possible sum is 1,000,000 - int is fine, and no overflow guard is needed.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
