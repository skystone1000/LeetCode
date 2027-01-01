# 3364. Minimum Positive Sum Subarray

**🟢&nbsp;Easy** · Array · Sliding Window · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/minimum-positive-sum-subarray/)

<a href="https://youtu.be/d9kBDTzPBSw"><img src="https://i.ytimg.com/vi/d9kBDTzPBSw/maxresdefault.jpg" alt="Watch the full explainer: Minimum Positive Sum Subarray" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/d9kBDTzPBSw)** · **[▶ Watch the Short](https://youtu.be/owf5DZMZabQ)**

## The problem in short

Find the smallest positive sum of a subarray whose length is between l and r, or -1 if none is positive.

## Code

**[C++](%233364.%20Minimum%20Positive%20Sum%20Subarray.cpp)** · **[Java](%233364.%20Minimum%20Positive%20Sum%20Subarray.java)** · **[Python](%233364.%20Minimum%20Positive%20Sum%20Subarray.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Sum Every Window | `O(n³)` | `O(1)` |
| 2 | Sliding Window per Size | `O(n²)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Only a total above zero is a candidate, so a negative or zero window is skipped rather than kept as a minimum.
- Sliding a window of fixed size changes its total by one number in and one number out.
- Trying each size from l to r on its own keeps every window a fixed size, which is what lets it slide.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
