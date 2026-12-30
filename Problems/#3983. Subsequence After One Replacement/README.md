# 3983. Subsequence After One Replacement

**🟡&nbsp;Medium** · Two Pointers · String · [LeetCode ↗](https://leetcode.com/problems/subsequence-after-one-replacement/)

<a href="https://youtu.be/eLoSPy4hfUU"><img src="https://i.ytimg.com/vi/eLoSPy4hfUU/maxresdefault.jpg" alt="Watch the full explainer: Subsequence After One Replacement" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/eLoSPy4hfUU)** · **[▶ Watch the Short](https://youtu.be/SobBTgQ99cc)**

## The problem in short

Change at most one letter of s so that s becomes a subsequence of t; return whether that is possible.

## Code

**[C++](%233983.%20Subsequence%20After%20One%20Replacement.cpp)** · **[Java](%233983.%20Subsequence%20After%20One%20Replacement.java)** · **[Python](%233983.%20Subsequence%20After%20One%20Replacement.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Replacement | `O(n·m)` | `O(1)` |
| 2 | Prefix and Suffix Matching | `O(n + m)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The replaced letter is a wildcard: it matches any one position of t.
- Match the part before it as early as possible and the part after it as late as possible.
- A wildcard at i fits exactly when left\[i\] \< right\[i\]: one prefix pass and one suffix pass, O(n + m).

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
