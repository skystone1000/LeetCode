# 2076. Process Restricted Friend Requests

**🔴&nbsp;Hard** · Union-Find · Graph Theory · [LeetCode ↗](https://leetcode.com/problems/process-restricted-friend-requests/)

<a href="https://youtu.be/o71Q1O93-ko"><img src="https://i.ytimg.com/vi/o71Q1O93-ko/maxresdefault.jpg" alt="Watch the full explainer: Process Restricted Friend Requests" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/o71Q1O93-ko)** · **[▶ Watch the Short](https://youtu.be/E7XEvtdHWaU)**

## The problem in short

People send friend requests in order. Accept one unless it would connect two people who must never be friends, even indirectly.

## Code

**[C++](%232076.%20Process%20Restricted%20Friend%20Requests.cpp)** · **[Java](%232076.%20Process%20Restricted%20Friend%20Requests.java)** · **[Python](%232076.%20Process%20Restricted%20Friend%20Requests.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Search Both Groups | `O(q·(n + q + r))` | `O(n + q)` |
| 2 | Union-Find | `O(q·r·log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Accepting a request merges two whole friend groups, so the rule is about groups, not people.
- A restricted pair blocks a request only when its two leaders are exactly the request's two leaders.
- Union-find answers 'which group is this person in?' by following parents up to the leader.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
