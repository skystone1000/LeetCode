# 462. Minimum Moves to Equal Array Elements II

**🟡&nbsp;Medium** · Array · Math · Sorting · [LeetCode ↗](https://leetcode.com/problems/minimum-moves-to-equal-array-elements-ii/)

<a href="https://youtu.be/tUUojvBledk"><img src="https://i.ytimg.com/vi/tUUojvBledk/maxresdefault.jpg" alt="Watch the full explainer: Minimum Moves to Equal Array Elements II" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/tUUojvBledk)** · **[▶ Watch the Short](https://youtu.be/1hu4k95lQrA)**

## The problem in short

Each move raises or lowers one element by one. Return the fewest moves that make every element of the array equal.

## Code

**[C++](%230462.%20Minimum%20Moves%20to%20Equal%20Array%20Elements%20II.cpp)** · **[Java](%230462.%20Minimum%20Moves%20to%20Equal%20Array%20Elements%20II.java)** · **[Python](%230462.%20Minimum%20Moves%20to%20Equal%20Array%20Elements%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Target | `O(n²)` | `O(1)` |
| 2 | Sort, Then Take the Median | `O(n log n)` | `O(1)` |
| 3 | Quickselect the Median | `O(n) average` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- For the smallest and largest values, any target between them costs exactly their gap, so pair the values from both ends.
- The median sits inside every pair, so it is a best target, and the answer is each value's distance to it.
- Quickselect finds the median in linear time on average, without sorting the whole array.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
