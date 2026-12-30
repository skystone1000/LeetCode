# 1477. Find Two Non-overlapping Sub-arrays Each With Target Sum

**🟡&nbsp;Medium** · Array · Hash Table · Binary Search · Dynamic Programming · Sliding Window · [LeetCode ↗](https://leetcode.com/problems/find-two-non-overlapping-sub-arrays-each-with-target-sum/)

<a href="https://youtu.be/O9Z8j-NnQ7k"><img src="https://i.ytimg.com/vi/O9Z8j-NnQ7k/maxresdefault.jpg" alt="Watch the full explainer: Find Two Non-overlapping Sub-arrays Each With Target Sum" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/O9Z8j-NnQ7k)** · **[▶ Watch the Short](https://youtu.be/QBfrbVlP8mU)**

## The problem in short

Find two non-overlapping sub-arrays that each sum to target, and return the smallest possible total of their two lengths, or minus one.

## Code

**[C++](%231477.%20Find%20Two%20Non-overlapping%20Sub-arrays%20Each%20With%20Target%20Sum.cpp)** · **[Java](%231477.%20Find%20Two%20Non-overlapping%20Sub-arrays%20Each%20With%20Target%20Sum.java)** · **[Python](%231477.%20Find%20Two%20Non-overlapping%20Sub-arrays%20Each%20With%20Target%20Sum.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force: Every Pair of Valid Windows | `O(n^2)` | `O(n)` |
| 2 | Prefix and Suffix Minimums (the hints' approach) | `O(n)` | `O(n)` |
| 3 | One Sliding Window with a Running Best | `O(n)` | `O(n)` |

The code here is the last one, **One Sliding Window with a Running Best**.

## Key insights

- Every value is positive, so a window's sum only grows — that is precisely the condition that makes a single sliding window enough.
- Because each left edge admits at most one valid window, there are at most n candidates to consider, not n squared.
- Carrying the shortest window seen so far on the left turns finding a non-overlapping partner into one array lookup.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
