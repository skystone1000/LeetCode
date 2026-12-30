# 2778. Sum of Squares of Special Elements

**🟢&nbsp;Easy** · Array · Enumeration · [LeetCode ↗](https://leetcode.com/problems/sum-of-squares-of-special-elements/)

<a href="https://youtu.be/zyADJTIP0CY"><img src="https://i.ytimg.com/vi/zyADJTIP0CY/maxresdefault.jpg" alt="Watch the full explainer: Sum of Squares of Special Elements" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/zyADJTIP0CY)** · **[▶ Watch the Short](https://youtu.be/7pLUhQ_VuHU)**

## The problem in short

Positions are numbered from one. Square every value whose position divides the array's length, and return the sum.

## Code

**[C++](%232778.%20Sum%20of%20Squares%20of%20Special%20Elements.cpp)** · **[Java](%232778.%20Sum%20of%20Squares%20of%20Special%20Elements.java)** · **[Python](%232778.%20Sum%20of%20Squares%20of%20Special%20Elements.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Scan Every Position | `O(n)` | `O(1)` |
| 2 | Divisor Pairs to the Square Root | `O(√n)` | `O(1)` |

The code here is the last one, **Divisor Pairs to the Square Root**.

## Key insights

- A position is special exactly when it is a divisor of the length, so the question is really about the divisors of n, not about the array.
- Divisors pair up as i and n / i, and the smaller partner is at most the square root of n, so a walk to the square root finds them all.
- When n is a perfect square its root pairs with itself, and adding that square twice is the one bug this approach invites.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
