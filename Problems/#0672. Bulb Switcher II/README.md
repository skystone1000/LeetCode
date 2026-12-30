# 672. Bulb Switcher II

**🟡&nbsp;Medium** · Math · Bit Manipulation · Depth-First Search · Breadth-First Search · [LeetCode ↗](https://leetcode.com/problems/bulb-switcher-ii/)

<a href="https://youtu.be/TjvKf0C0wEA"><img src="https://i.ytimg.com/vi/TjvKf0C0wEA/maxresdefault.jpg" alt="Watch the Short: Bulb Switcher II" width="560"></a>

**[▶ Watch the Short](https://youtu.be/TjvKf0C0wEA)**

## The problem in short

n bulbs start on; four buttons flip different groups. Count the distinct statuses after exactly that many button pushes.

## Code

**[C++](%230672.%20Bulb%20Switcher%20II.cpp)** · **[Java](%230672.%20Bulb%20Switcher%20II.java)** · **[Python](%230672.%20Bulb%20Switcher%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate Press by Press | `O(presses · n)` | `O(n)` |
| 2 | Try Every Button Parity | `O(1)` | `O(1)` |
| 3 | Count by Cases | `O(1)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Pressing the same button twice undoes it and the order of presses never matters, so only each button's odd or even count matters.
- The first three bulbs decide every later bulb, and button 1 equals buttons 2 and 3 together, so there are at most eight statuses.
- With two presses, every status except button 4 pressed alone is reachable, giving seven; three or more presses reach all eight.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
