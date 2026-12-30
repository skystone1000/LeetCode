# 3842. Toggle Light Bulbs

**🟢&nbsp;Easy** · Array · Hash Table · Sorting · Simulation · [LeetCode ↗](https://leetcode.com/problems/toggle-light-bulbs/)

<a href="https://youtu.be/cEkAu1guvAs"><img src="https://i.ytimg.com/vi/cEkAu1guvAs/maxresdefault.jpg" alt="Watch the Short: Toggle Light Bulbs" width="560"></a>

**[▶ Watch the Short](https://youtu.be/cEkAu1guvAs)**

## The problem in short

A hundred lights start off. Each number in the list flips that bulb. Return the ones left on, in ascending order.

## Code

**[C++](%233842.%20Toggle%20Light%20Bulbs.cpp)** · **[Java](%233842.%20Toggle%20Light%20Bulbs.java)** · **[Python](%233842.%20Toggle%20Light%20Bulbs.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Count Each Bulb | `O(d · n)` | `O(1)` |
| 2 | Sort and Count Runs | `O(n log n)` | `O(n)` |
| 3 | Flip a Switch per Bulb | `O(n + d)` | `O(d)` |

Each file has every approach, in this order.

## Key insights

- Flipping a bulb twice undoes it, so a bulb ends on exactly when it appears an odd number of times.
- With only 100 bulbs, an array of switches indexed by bulb number replaces any hash set.
- Reading the switches from bulb 1 to bulb 100 produces the answer already sorted, so no sort is needed.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
