# 1606. Find Servers That Handled Most Number of Requests

**🔴&nbsp;Hard** · Array · Heap (Priority Queue) · Simulation · Ordered Set · [LeetCode ↗](https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/)

<a href="https://youtu.be/70S1yWnQxjQ"><img src="https://i.ytimg.com/vi/70S1yWnQxjQ/maxresdefault.jpg" alt="Watch the full explainer: Find Servers That Handled Most Number of Requests" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/70S1yWnQxjQ)** · **[▶ Watch the Short](https://youtu.be/vz5MOo8wSeQ)**

## The problem in short

Request i tries server i % k, then the next free one, wrapping around; dropped if all are busy. Return the busiest servers.

## Code

**[C++](%231606.%20Find%20Servers%20That%20Handled%20Most%20Number%20of%20Requests.cpp)** · **[Java](%231606.%20Find%20Servers%20That%20Handled%20Most%20Number%20of%20Requests.java)** · **[Python](%231606.%20Find%20Servers%20That%20Handled%20Most%20Number%20of%20Requests.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Scan from i % k | `O(n · k)` | `O(k)` |
| 2 | Ordered Set + Heap | `O(n log k)` | `O(k)` |

Each file has every approach, in this order.

## Key insights

- Next free server at or after i % k, wrapping around, is a lower-bound lookup on a sorted set of free ids.
- A min-heap of end times says which servers are back before each request arrives.
- Arrival plus load can reach two billion, so the end time needs a 64-bit integer.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
