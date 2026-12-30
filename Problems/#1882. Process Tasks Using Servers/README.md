# 1882. Process Tasks Using Servers

**🟡&nbsp;Medium** · Array · Heap (Priority Queue) · [LeetCode ↗](https://leetcode.com/problems/process-tasks-using-servers/)

<a href="https://youtu.be/QxW0lwIpGXg"><img src="https://i.ytimg.com/vi/QxW0lwIpGXg/maxresdefault.jpg" alt="Watch the full explainer: Process Tasks Using Servers" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/QxW0lwIpGXg)** · **[▶ Watch the Short](https://youtu.be/LV-XaWe_aIE)**

## The problem in short

Each task j arrives at second j and takes the lightest free server, lowest index on a tie. Return which server each task gets.

## Code

**[C++](%231882.%20Process%20Tasks%20Using%20Servers.cpp)** · **[Java](%231882.%20Process%20Tasks%20Using%20Servers.java)** · **[Python](%231882.%20Process%20Tasks%20Using%20Servers.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Scan Every Server | `O(m · n)` | `O(n)` |
| 2 | Two Heaps | `O((n + m) log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Two orders matter at once: the free servers by weight then index, and the busy servers by the second they finish.
- When nobody is free, the clock jumps straight to the next release instead of ticking one second at a time.
- The clock can pass two billion, since tasks can wait behind each other, so it needs a 64-bit integer.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
