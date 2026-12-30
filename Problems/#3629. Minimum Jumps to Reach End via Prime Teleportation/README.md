# 3629. Minimum Jumps to Reach End via Prime Teleportation

**🟡&nbsp;Medium** · Array · Hash Table · Math · Breadth-First Search · Number Theory · [LeetCode ↗](https://leetcode.com/problems/minimum-jumps-to-reach-end-via-prime-teleportation/)

## The problem in short

Find minimum BFS jumps from index 0 to n-1, allowing adjacent steps or prime-factor teleportation between elements.

## Code

**[C++](%233629.%20Minimum%20Jumps%20to%20Reach%20End%20via%20Prime%20Teleportation.cpp)** · **[Java](%233629.%20Minimum%20Jumps%20to%20Reach%20End%20via%20Prime%20Teleportation.java)** · **[Python](%233629.%20Minimum%20Jumps%20to%20Reach%20End%20via%20Prime%20Teleportation.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force BFS | `O(n^2)` | `O(n)` |
| 2 | BFS + Prime Factorisation + Factor-to-Index Map | `O(n * sqrt(M) + n) where M = max(nums[i]) = 10^6` | `O(n + P) where P is total prime-factor entries` |

The code here is the last one, **BFS + Prime Factorisation + Factor-to-Index Map**.

## Key insights

- Group indices by shared prime factors so teleportation reaches all compatible nodes in O(1) amortised time.
- Delete a prime key from the map after first use to ensure each teleportation group is processed at most once across the entire BFS.
- Trial division up to sqrt(nums\[i\]) is sufficient because every composite number has a prime factor \<= its square root.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
