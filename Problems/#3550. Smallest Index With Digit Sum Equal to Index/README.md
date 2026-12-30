# 3550. Smallest Index With Digit Sum Equal to Index

**🟢&nbsp;Easy** · Array · Math · [LeetCode ↗](https://leetcode.com/problems/smallest-index-with-digit-sum-equal-to-index/)

<a href="https://youtu.be/gSYDJaXcQmY"><img src="https://i.ytimg.com/vi/gSYDJaXcQmY/maxresdefault.jpg" alt="Watch the full explainer: Smallest Index With Digit Sum Equal to Index" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/gSYDJaXcQmY)** · **[▶ Watch the Short](https://youtu.be/YWft7RYfhB4)**

## The problem in short

Find the earliest position whose value has digits adding up to that same position. Return minus one when no position works.

## Code

**[C++](%233550.%20Smallest%20Index%20With%20Digit%20Sum%20Equal%20to%20Index.cpp)** · **[Java](%233550.%20Smallest%20Index%20With%20Digit%20Sum%20Equal%20to%20Index.java)** · **[Python](%233550.%20Smallest%20Index%20With%20Digit%20Sum%20Equal%20to%20Index.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Scan Every Index | `O(n log M)` | `O(1)` |
| 2 | Stop at the Digit-Sum Ceiling | `O(1)` | `O(1)` |

The code here is the last one, **Stop at the Digit-Sum Ceiling**.

## Key insights

- Values stop at a thousand, so the digits of any value add to at most twenty-seven, which caps both the answer and the scan at position twenty-seven.
- Smallest index means the first agreement found in a left-to-right walk is already the answer, so nothing needs comparing afterwards.
- A value's digit sum depends on that value alone, so no state carries from one position to the next and the walk needs no memory.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
