# 3420. Count Non-Decreasing Subarrays After K Operations

**🔴&nbsp;Hard** · Array · Stack · Segment Tree · Queue · Sliding Window · Monotonic Stack · Monotonic Queue · [LeetCode ↗](https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/)

<a href="https://youtu.be/5eKasaLbpQ8"><img src="https://i.ytimg.com/vi/5eKasaLbpQ8/maxresdefault.jpg" alt="Watch the full explainer: Count Non-Decreasing Subarrays After K Operations" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/5eKasaLbpQ8)** · **[▶ Watch the Short](https://youtu.be/hDuTGjaPi7U)**

## The problem in short

Count the subarrays you can make non-decreasing with at most k increments.

## Code

**[C++](%233420.%20Count%20Non-Decreasing%20Subarrays%20After%20K%20Operations.cpp)** · **[Java](%233420.%20Count%20Non-Decreasing%20Subarrays%20After%20K%20Operations.java)** · **[Python](%233420.%20Count%20Non-Decreasing%20Subarrays%20After%20K%20Operations.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Grow From Every Left End | `O(n²)` | `O(1)` |
| 2 | Sliding Window, Monotonic Queue | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The cost of a subarray is the sum of gaps between each number and the running maximum before it.
- A wider window never costs less, so the right ends that fit form one range for each left end.
- Sweeping right to left makes the hard update, a new left number, a merge of maximums in a queue.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
