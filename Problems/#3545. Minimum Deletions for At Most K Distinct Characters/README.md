# 3545. Minimum Deletions for At Most K Distinct Characters

**🟢&nbsp;Easy** · Hash Table · String · Greedy · Sorting · Counting · [LeetCode ↗](https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/)

<a href="https://youtu.be/w-Txjo8KXqM"><img src="https://i.ytimg.com/vi/w-Txjo8KXqM/maxresdefault.jpg" alt="Watch the full explainer: Minimum Deletions for At Most K Distinct Characters" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/w-Txjo8KXqM)** · **[▶ Watch the Short](https://youtu.be/fdLhTjd3zW4)**

## The problem in short

Delete as few characters as possible so the string keeps at most k different letters.

## Code

**[C++](%233545.%20Minimum%20Deletions%20for%20At%20Most%20K%20Distinct%20Characters.cpp)** · **[Java](%233545.%20Minimum%20Deletions%20for%20At%20Most%20K%20Distinct%20Characters.java)** · **[Python](%233545.%20Minimum%20Deletions%20for%20At%20Most%20K%20Distinct%20Characters.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Set to Keep | `O(n + 2^u)` | `O(u)` |
| 2 | Delete the Rarest Letters | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Removing a letter means deleting every copy of it.
- Exactly distinct minus k letters must go, so pick the ones with the smallest counts.
- With only 26 letters, sorting the counts is a fixed cost.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
