# 115. Distinct Subsequences

**🔴&nbsp;Hard** · String · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/distinct-subsequences/)

## The problem in short

Count how many distinct ways you can delete characters from s and be left with exactly t.

## Code

**[C++](%230115.%20Distinct%20Subsequences.cpp)** · **[Java](%230115.%20Distinct%20Subsequences.java)** · **[Python](%230115.%20Distinct%20Subsequences.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Enumerate Every Subsequence | `O(C(n,m) * m)` | `O(m)` |
| 2 | Recursion With Memoization | `O(n*m)` | `O(n*m)` |
| 3 | Bottom-Up 2D Table | `O(n*m)` | `O(n*m)` |
| 4 | One Row, Filled Backwards | `O(n*m)` | `O(m)` |

The code here is the last one, **One Row, Filled Backwards**.

## Key insights

- dp\[j\] = the number of ways to build t's first j characters from the prefix of s read so far; dp\[0\] = 1 because the empty target is always reachable by picking nothing.
- Each row depends only on the row directly above it, so one array suffices — but only if j is walked downwards, since dp\[j\] must read dp\[j-1\] from before the current character.
- Walking j upwards reads a dp\[j-1\] the same character already updated, which counts subsequences that reuse one position twice — the single most common bug in this problem.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
