# 3500. Minimum Cost to Divide Array Into Subarrays

**🔴&nbsp;Hard** · Array · Dynamic Programming · Prefix Sum · Li Chao Tree · [LeetCode ↗](https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/)

## The problem in short

Cut nums into ordered pieces; piece i pays (running sum + k·i) × its cost sum. Find the cheapest total.

## Code

**[C++](%233500.%20Minimum%20Cost%20to%20Divide%20Array%20Into%20Subarrays.cpp)** · **[Java](%233500.%20Minimum%20Cost%20to%20Divide%20Array%20Into%20Subarrays.java)** · **[Python](%233500.%20Minimum%20Cost%20to%20Divide%20Array%20Into%20Subarrays.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every First Cut | `O(2^n)` | `O(n)` |
| 2 | Remember Each Start | `O(n^2)` | `O(n)` |
| 3 | Fill the Table | `O(n^2)` | `O(n)` |
| 4 | Keep the Lowest Lines | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Charge k early: a piece starting at i adds k times every cost from i to the end, so its place in line stops mattering.
- f(i) = k × (cost from i to the end) + the min over ends j of preNum\[j+1\] × (the piece's cost) + f(j+1).
- Each end is a straight line in preCost\[i\], and the queries only move one way, so a deque of lines finds the min in O(n).

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
