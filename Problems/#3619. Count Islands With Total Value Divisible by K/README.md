# 3619. Count Islands With Total Value Divisible by K

**🟡&nbsp;Medium** · Array · Depth-First Search · Breadth-First Search · Union-Find · Matrix · [LeetCode ↗](https://leetcode.com/problems/count-islands-with-total-value-divisible-by-k/)

<a href="https://youtu.be/YaVpJE7SM_c"><img src="https://i.ytimg.com/vi/YaVpJE7SM_c/maxresdefault.jpg" alt="Watch the full explainer: Count Islands With Total Value Divisible by K" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/YaVpJE7SM_c)** · **[▶ Watch the Short](https://youtu.be/UN0NAaczQJg)**

## The problem in short

A grid of numbers, where every positive cell is land. Count the islands whose cells add up to a multiple of k.

## Code

**[C++](%233619.%20Count%20Islands%20With%20Total%20Value%20Divisible%20by%20K.cpp)** · **[Java](%233619.%20Count%20Islands%20With%20Total%20Value%20Divisible%20by%20K.java)** · **[Python](%233619.%20Count%20Islands%20With%20Total%20Value%20Divisible%20by%20K.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Union-Find, Then Sum Each Root | `O(m * n · log(m * n))` | `O(m * n)` |
| 2 | Flood Fill and Sum Each Island | `O(m * n)` | `O(m * n)` |

Each file has every approach, in this order.

## Key insights

- Each island is a connected component, so one flood fill finds all of its cells.
- Add values during the fill, and sinking each cell to 0 marks it visited for free.
- A total can reach 10^5 × 10^6 = 10^11, so the sum needs a 64-bit integer.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
