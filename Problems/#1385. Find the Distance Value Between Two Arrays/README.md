# 1385. Find the Distance Value Between Two Arrays

**🟢&nbsp;Easy** · Array · Two Pointers · Binary Search · Sorting · [LeetCode ↗](https://leetcode.com/problems/find-the-distance-value-between-two-arrays/)

<a href="https://youtu.be/evkqgyNMAeA"><img src="https://i.ytimg.com/vi/evkqgyNMAeA/maxresdefault.jpg" alt="Watch the full explainer: Find the Distance Value Between Two Arrays" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/evkqgyNMAeA)** · **[▶ Watch the Short](https://youtu.be/0JSoYMrunbk)**

## The problem in short

Count the values in arr1 that are more than d away from every value in arr2.

## Code

**[C++](%231385.%20Find%20the%20Distance%20Value%20Between%20Two%20Arrays.cpp)** · **[Java](%231385.%20Find%20the%20Distance%20Value%20Between%20Two%20Arrays.java)** · **[Python](%231385.%20Find%20the%20Distance%20Value%20Between%20Two%20Arrays.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Every Pair | `O(n · m)` | `O(1)` |
| 2 | Sort, Then Binary Search | `O((n + m) log m)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- x fails exactly when some value of arr2 lands in the window from x - d to x + d.
- In a sorted arr2, the first value at least x - d is the only one that needs checking.
- Sorting once and binary searching per value turns n times m into (n + m) log m.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
