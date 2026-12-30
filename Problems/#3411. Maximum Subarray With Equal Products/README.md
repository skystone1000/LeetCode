# 3411. Maximum Subarray With Equal Products

**🟢&nbsp;Easy** · Array · Math · Sliding Window · Enumeration · Number Theory · [LeetCode ↗](https://leetcode.com/problems/maximum-subarray-with-equal-products/)

<a href="https://youtu.be/--pgHTEnMO4"><img src="https://i.ytimg.com/vi/--pgHTEnMO4/maxresdefault.jpg" alt="Watch the full explainer: Maximum Subarray With Equal Products" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/--pgHTEnMO4)** · **[▶ Watch the Short](https://youtu.be/B_tAc_1rv7A)**

## The problem in short

Find the longest subarray whose product equals its LCM times its GCD — the numbers in it must share no prime factor.

## Code

**[C++](%233411.%20Maximum%20Subarray%20With%20Equal%20Products.cpp)** · **[Java](%233411.%20Maximum%20Subarray%20With%20Equal%20Products.java)** · **[Python](%233411.%20Maximum%20Subarray%20With%20Equal%20Products.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Every Subarray | `O(n²)` | `O(1)` |
| 2 | Coprime Sliding Window | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Two numbers always pass, because a × b = lcm(a, b) × gcd(a, b).
- With three or more numbers, prod == lcm × gcd only when no two numbers share a prime factor.
- Every value is at most 10, so only the primes 2, 3, 5 and 7 matter, and a sliding window runs in O(n).

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
