# 3886. Sum of Sortable Integers

**🔴&nbsp;Hard** · Array · Math · Sorting · Enumeration · [LeetCode ↗](https://leetcode.com/problems/sum-of-sortable-integers/)

<a href="https://youtu.be/NgNVCzyldk8"><img src="https://i.ytimg.com/vi/NgNVCzyldk8/maxresdefault.jpg" alt="Watch the full explainer: Sum of Sortable Integers" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/NgNVCzyldk8)** · **[▶ Watch the Short](https://youtu.be/AP9VTB9Zkqw)**

## The problem in short

Try every divisor k of n. A k is sortable when every block of length k reads, around a circle, with at most one drop, and no block starts below the largest value of the block before it.

## Code

**[C++](%233886.%20Sum%20of%20Sortable%20Integers.cpp)** · **[Java](%233886.%20Sum%20of%20Sortable%20Integers.java)** · **[Python](%233886.%20Sum%20of%20Sortable%20Integers.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Rotation | `O(n²)` | `O(n)` |
| 2 | Count the Drops | `O(n · d(n))` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Rotation never changes a block's circular order, so a block can be sorted by rotating exactly when, read around a circle, it drops at most once.
- Rotation never moves a value between blocks, so each block must already hold the values of its own slice of the sorted array.
- k must divide n, and a number up to 100,000 has at most 128 divisors, so one linear pass per divisor is fast.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
