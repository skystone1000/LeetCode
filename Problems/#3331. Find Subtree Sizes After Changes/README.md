# 3331. Find Subtree Sizes After Changes

**🟡&nbsp;Medium** · Array · Hash Table · String · Tree · Depth-First Search · [LeetCode ↗](https://leetcode.com/problems/find-subtree-sizes-after-changes/)

<a href="https://youtu.be/gmTrNa1S5Ys"><img src="https://i.ytimg.com/vi/gmTrNa1S5Ys/maxresdefault.jpg" alt="Watch the full explainer: Find Subtree Sizes After Changes" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/gmTrNa1S5Ys)** · **[▶ Watch the Short](https://youtu.be/PuN8VYNAGy8)**

## The problem in short

Every node moves under its closest ancestor with the same letter, all at once. Return each node's subtree size in the new tree.

## Code

**[C++](%233331.%20Find%20Subtree%20Sizes%20After%20Changes.cpp)** · **[Java](%233331.%20Find%20Subtree%20Sizes%20After%20Changes.java)** · **[Python](%233331.%20Find%20Subtree%20Sizes%20After%20Changes.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Walk Up From Every Node | `O(n²)` | `O(n)` |
| 2 | Nearest Letter Table | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Every move uses the ORIGINAL tree, because all the changes happen at the same time.
- The closest ancestor with a letter is the parent's closest one, unless the node itself has that letter.
- A new parent is always an old ancestor, so a parents-first order is still valid in the new tree.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
