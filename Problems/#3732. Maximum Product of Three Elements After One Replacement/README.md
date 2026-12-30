# 3732. Maximum Product of Three Elements After One Replacement

**🟡&nbsp;Medium** · Array · Math · Greedy · Sorting · [LeetCode ↗](https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/)

## The problem in short

Replace exactly one element with any value from -100000 up to 100000, then return the largest product of three elements at distinct indices.

## Code

**[C++](%233732.%20Maximum%20Product%20of%20Three%20Elements%20After%20One%20Replacement.cpp)** · **[Java](%233732.%20Maximum%20Product%20of%20Three%20Elements%20After%20One%20Replacement.java)** · **[Python](%233732.%20Maximum%20Product%20of%20Three%20Elements%20After%20One%20Replacement.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Pair | `O(n^2)` | `O(1)` |
| 2 | Two Largest Sizes | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The replaced value can be 100000 or -100000, so the sign of the product is always ours to choose.
- Only the sizes of the two kept values matter: the answer is the two largest absolute values times 100000.
- One pass that keeps the top two sizes finds them in O(n) time and O(1) space.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
