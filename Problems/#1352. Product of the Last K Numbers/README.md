# 1352. Product of the Last K Numbers

**🟡&nbsp;Medium** · Array · Math · Design · Data Stream · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/product-of-the-last-k-numbers/)

<a href="https://youtu.be/ek-VQ4brEbM"><img src="https://i.ytimg.com/vi/ek-VQ4brEbM/maxresdefault.jpg" alt="Watch the full explainer: Product of the Last K Numbers" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/ek-VQ4brEbM)** · **[▶ Watch the Short](https://youtu.be/IfJUjZW-6SE)**

## The problem in short

Build a class that takes a stream of numbers and returns the product of the last k numbers added.

## Code

**[C++](%231352.%20Product%20of%20the%20Last%20K%20Numbers.cpp)** · **[Java](%231352.%20Product%20of%20the%20Last%20K%20Numbers.java)** · **[Python](%231352.%20Product%20of%20the%20Last%20K%20Numbers.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Multiply the Last K | `O(k) per query` | `O(n)` |
| 2 | Prefix Products with Reset | `O(1) per call` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The product of the last k numbers is the newest running product divided by the running product k places earlier.
- A 0 makes every later running product 0, so restart the list at each 0 instead of dividing by it.
- If k is at least the list's length, the last k numbers include that 0 and the answer is 0.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
