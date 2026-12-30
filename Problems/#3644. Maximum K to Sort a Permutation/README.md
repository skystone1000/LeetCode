# 3644. Maximum K to Sort a Permutation

**🟡&nbsp;Medium** · Array · Bit Manipulation · [LeetCode ↗](https://leetcode.com/problems/maximum-k-to-sort-a-permutation/)

<a href="https://youtu.be/kEKHT-hFk34"><img src="https://i.ytimg.com/vi/kEKHT-hFk34/maxresdefault.jpg" alt="Watch the full explainer: Maximum K to Sort a Permutation" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/kEKHT-hFk34)** · **[▶ Watch the Short](https://youtu.be/yErbhdzyhzw)**

## The problem in short

Two values may swap only when their bitwise AND is exactly k. Find the largest k that still lets you sort the permutation.

## Code

**[C++](%233644.%20Maximum%20K%20to%20Sort%20a%20Permutation.cpp)** · **[Java](%233644.%20Maximum%20K%20to%20Sort%20a%20Permutation.java)** · **[Python](%233644.%20Maximum%20K%20to%20Sort%20a%20Permutation.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every k | `O(n³)` | `O(n)` |
| 2 | Test k on the Misplaced | `O(n²)` | `O(n)` |
| 3 | AND the Misplaced Values | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Every value that is out of place must take part in at least one swap, so k can only use bits that every misplaced value has.
- The largest number whose bits sit inside all of them is their AND.
- That AND always works: the value equal to k ANDs to exactly k with every misplaced value, so it can ferry each one home.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
