# 940. Distinct Subsequences II

**🔴&nbsp;Hard** · String · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/distinct-subsequences-ii/)

## The problem in short

Count the distinct non-empty strings you can spell by deleting characters from s, modulo 1e9+7.

## Code

**[C++](%230940.%20Distinct%20Subsequences%20II.cpp)** · **[Java](%230940.%20Distinct%20Subsequences%20II.java)** · **[Python](%230940.%20Distinct%20Subsequences%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Enumerate Into a Hash Set | `O(2^n * n)` | `O(2^n * n)` |
| 2 | Double, Then Subtract the Last Occurrence | `O(n)` | `O(n)` |
| 3 | Count by Last Letter | `O(26n)` | `O(26)` |

The code here is the last one, **Count by Last Letter**.

## Key insights

- end\[c\], the number of distinct subsequences ending in letter c, is the state that makes deduplication automatic — reading a c recomputes end\[c\] from scratch, and the new value already counts every string the old one did.
- Overwriting instead of adding is the entire trick. Adding would count every subsequence ending in an earlier copy of that letter a second time; overwriting counts it exactly once.
- The classic recurrence doubles dp\[i-1\] and then subtracts dp\[last-1\]. It computes the same numbers, but that subtraction runs under a modulus — the running value can go negative, and forgetting to add MOD back is the most common wrong answer on this problem.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
