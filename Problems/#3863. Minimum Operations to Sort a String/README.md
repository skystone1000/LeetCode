# 3863. Minimum Operations to Sort a String

**🟡&nbsp;Medium** · String · [LeetCode ↗](https://leetcode.com/problems/minimum-operations-to-sort-a-string/)

<a href="https://youtu.be/gA9ZrzaN78g"><img src="https://i.ytimg.com/vi/gA9ZrzaN78g/maxresdefault.jpg" alt="Watch the full explainer: Minimum Operations to Sort a String" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/gA9ZrzaN78g)** · **[▶ Watch the Short](https://youtu.be/gqo6Kx3JqLw)**

## The problem in short

Each move sorts any substring except the whole string. Find the fewest moves that sort s, or -1. The answer is never above three.

## Code

**[C++](%233863.%20Minimum%20Operations%20to%20Sort%20a%20String.cpp)** · **[Java](%233863.%20Minimum%20Operations%20to%20Sort%20a%20String.java)** · **[Python](%233863.%20Minimum%20Operations%20to%20Sort%20a%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate the Two Sorts | `O(n log n)` | `O(n)` |
| 2 | Check the Ends | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A move that sorts a smaller window can always be replaced by sorting everything but the first letter, or everything but the last, without doing worse.
- Only the smallest and largest letters decide the answer: one of them already at its own end means one move, one of them able to get there in one move means two.
- With three or more letters the answer is never above three, and only a two-letter string out of order is impossible.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
