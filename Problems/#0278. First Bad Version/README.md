# 278. First Bad Version

**🟢&nbsp;Easy** · Binary Search · Interactive · [LeetCode ↗](https://leetcode.com/problems/first-bad-version/)

<a href="https://youtu.be/_QGWUSnhmbs"><img src="https://i.ytimg.com/vi/_QGWUSnhmbs/maxresdefault.jpg" alt="Watch the Short: First Bad Version" width="560"></a>

**[▶ Watch the Short](https://youtu.be/_QGWUSnhmbs)**

## The problem in short

Versions 1 to n turn bad at some point and stay bad. Find the first bad version using as few API calls as possible.

## Code

**[C++](%230278.%20First%20Bad%20Version.cpp)** · **[Java](%230278.%20First%20Bad%20Version.java)** · **[Python](%230278.%20First%20Bad%20Version.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Linear Scan | `O(n)` | `O(1)` |
| 2 | Binary Search | `O(log n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Good versions come first and bad ones after, so one call at mid rules out half the range.
- A bad mid might itself be the answer, so hi moves to mid, not mid - 1.
- lo + (hi - lo) / 2 keeps the middle from overflowing when n is near 2^31.

## Older solution

Solved before the videos, and kept as it was.

- [#0278 First Bad Version.cpp](old/%230278%20First%20Bad%20Version.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
