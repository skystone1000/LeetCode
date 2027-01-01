# 2243. Calculate Digit Sum of a String

**🟢&nbsp;Easy** · String · Simulation · [LeetCode ↗](https://leetcode.com/problems/calculate-digit-sum-of-a-string/)

<a href="https://youtu.be/921QbPIoyfY"><img src="https://i.ytimg.com/vi/921QbPIoyfY/maxresdefault.jpg" alt="Watch the full explainer: Calculate Digit Sum of a String" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/921QbPIoyfY)** · **[▶ Watch the Short](https://youtu.be/ON32ocQNWEI)**

## The problem in short

Split s into groups of k digits, replace each group by its digit sum, and repeat until s has at most k digits.

## Code

**[C++](%232243.%20Calculate%20Digit%20Sum%20of%20a%20String.cpp)** · **[Java](%232243.%20Calculate%20Digit%20Sum%20of%20a%20String.java)** · **[Python](%232243.%20Calculate%20Digit%20Sum%20of%20a%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Cut Out Each Group | `O(n log_k n)` | `O(n)` |
| 2 | One Pass Per Round | `O(n log_k n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The rules are the algorithm: with at most 100 digits, simulating every round is fast enough.
- A group ends every k digits or at the end of s, so the last group may be shorter than k.
- Each round divides the length by about k, so there are about log\_k n rounds, each reading at most n digits: O(n log\_k n) time.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
