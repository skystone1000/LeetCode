# 3884. First Matching Character From Both Ends

**🟢&nbsp;Easy** · Two Pointers · String · [LeetCode ↗](https://leetcode.com/problems/first-matching-character-from-both-ends/)

<a href="https://youtu.be/W9vNolgOTgs"><img src="https://i.ytimg.com/vi/W9vNolgOTgs/maxresdefault.jpg" alt="Watch the full explainer: First Matching Character From Both Ends" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/W9vNolgOTgs)** · **[▶ Watch the Short](https://youtu.be/fpdbsgVJWlI)**

## The problem in short

Find the smallest index i whose letter equals the letter at the mirrored index n - 1 - i, or return -1.

## Code

**[C++](%233884.%20First%20Matching%20Character%20From%20Both%20Ends.cpp)** · **[Java](%233884.%20First%20Matching%20Character%20From%20Both%20Ends.java)** · **[Python](%233884.%20First%20Matching%20Character%20From%20Both%20Ends.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Reverse and Compare | `O(n)` | `O(n)` |
| 2 | Two Pointers | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Index i and index n - 1 - i are mirrors: the same distance from either end.
- Past the middle every pair repeats, so only the front half needs checking — and an odd-length string always matches at its middle.
- Two pointers walking inward read each letter at most once: O(n) time, O(1) space.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
