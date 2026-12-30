# 2747. Count Zero Request Servers

**🟡&nbsp;Medium** · Array · Hash Table · Sliding Window · Sorting · [LeetCode ↗](https://leetcode.com/problems/count-zero-request-servers/)

<a href="https://youtu.be/mJYshFrPifg"><img src="https://i.ytimg.com/vi/mJYshFrPifg/maxresdefault.jpg" alt="Watch the full explainer: Count Zero Request Servers" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/mJYshFrPifg)** · **[▶ Watch the Short](https://youtu.be/cllJDE1qAJ4)**

## The problem in short

For each query time q, count the servers with no request between q - x and q.

## Code

**[C++](%232747.%20Count%20Zero%20Request%20Servers.cpp)** · **[Java](%232747.%20Count%20Zero%20Request%20Servers.java)** · **[Python](%232747.%20Count%20Zero%20Request%20Servers.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Scan Every Log | `O(Q · (n + L))` | `O(n)` |
| 2 | Sort, Then Slide a Window | `O(L log L + Q log Q)` | `O(n + Q)` |

Each file has every approach, in this order.

## Key insights

- A server is idle exactly when none of its logs fall inside the window from q - x to q.
- Sorting the logs and the queries by time makes the window only move forward, so each log enters once and leaves once.
- A count per server, not a set, is what lets a server stay busy when only one of its logs leaves.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
