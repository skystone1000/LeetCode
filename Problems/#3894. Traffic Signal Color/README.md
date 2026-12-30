# 3894. Traffic Signal Color

**🟢&nbsp;Easy** · Math · String · Simulation · [LeetCode ↗](https://leetcode.com/problems/traffic-signal-color/)

## The problem in short

A traffic light's timer gives the seconds left. Zero is green, thirty is orange, above thirty up to ninety is red, anything else invalid.

## Code

**[C++](%233894.%20Traffic%20Signal%20Color.cpp)** · **[Java](%233894.%20Traffic%20Signal%20Color.java)** · **[Python](%233894.%20Traffic%20Signal%20Color.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Lookup Table | `O(T)` | `O(T)` |
| 2 | Check Each Rule | `O(1)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The three rules never overlap, so checking them one after another gives the answer directly.
- Exactly 30 is Orange while 31 through 90 is Red, so the lower bound of the Red range is strict.
- Any timer that no rule matches, like 5 or 200, falls through to Invalid.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
