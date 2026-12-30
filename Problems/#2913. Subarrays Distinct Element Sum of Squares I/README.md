# 2913. Subarrays Distinct Element Sum of Squares I

**🟢&nbsp;Easy** · Array · Hash Table · Binary Indexed Tree · Segment Tree · [LeetCode ↗](https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-i/)

<a href="https://youtu.be/SbQ1nwguLGs"><img src="https://i.ytimg.com/vi/SbQ1nwguLGs/maxresdefault.jpg" alt="Watch the full explainer: Subarrays Distinct Element Sum of Squares I" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/SbQ1nwguLGs)** · **[▶ Watch the Short](https://youtu.be/JfDv2i0x598)**

## The problem in short

Every subarray scores the number of different values it holds, squared. Add up the scores of all subarrays.

## Code

**[C++](%232913.%20Subarrays%20Distinct%20Element%20Sum%20of%20Squares%20I.cpp)** · **[Java](%232913.%20Subarrays%20Distinct%20Element%20Sum%20of%20Squares%20I.java)** · **[Python](%232913.%20Subarrays%20Distinct%20Element%20Sum%20of%20Squares%20I.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Rebuild a Set per Subarray | `O(n³)` | `O(n)` |
| 2 | Grow the Window From Each Start | `O(n²)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Two subarrays with the same start differ by one element, so the distinct count of the longer one is the shorter one's plus at most one.
- Fixing the start and growing the end turns six independent recounts into one running set per start.
- Values are bounded by 100, so a flag array of 101 booleans is the whole set, with no hashing.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
