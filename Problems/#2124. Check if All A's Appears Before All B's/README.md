# 2124. Check if All A's Appears Before All B's

**🟢&nbsp;Easy** · String · [LeetCode ↗](https://leetcode.com/problems/check-if-all-as-appears-before-all-bs/)

<a href="https://youtu.be/HpVk3q2qfVY"><img src="https://i.ytimg.com/vi/HpVk3q2qfVY/maxresdefault.jpg" alt="Watch the full explainer: Check if All A's Appears Before All B's" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/HpVk3q2qfVY)** · **[▶ Watch the Short](https://youtu.be/p_Pp3UJTTMo)**

## The problem in short

Return true when no 'a' in the string comes after any 'b' — that is, all the a's come first.

## Code

**[C++](%232124.%20Check%20if%20All%20A%27s%20Appears%20Before%20All%20B%27s.cpp)** · **[Java](%232124.%20Check%20if%20All%20A%27s%20Appears%20Before%20All%20B%27s.java)** · **[Python](%232124.%20Check%20if%20All%20A%27s%20Appears%20Before%20All%20B%27s.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Every Pair | `O(n²)` | `O(1)` |
| 2 | Check Neighbours | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- An 'a' after a 'b' anywhere forces a 'b' directly before an 'a' somewhere, so only neighbours matter.
- The whole check is: does the string contain "ba"? If not, every 'a' comes first.
- One pass over neighbouring pairs runs in O(n) time and O(1) space.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
