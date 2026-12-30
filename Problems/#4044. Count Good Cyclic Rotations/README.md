# 4044. Count Good Cyclic Rotations

**🟡&nbsp;Medium** · Array · Sliding Window · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/count-good-cyclic-rotations/)

## The problem in short

Count the cyclic rotations of nums whose first half sums to strictly more than its second half.

## Code

**[C++](%234044.%20Count%20Good%20Cyclic%20Rotations.cpp)** · **[Java](%234044.%20Count%20Good%20Cyclic%20Rotations.java)** · **[Python](%234044.%20Count%20Good%20Cyclic%20Rotations.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Build Every Rotation | `O(n^2)` | `O(n)` |
| 2 | Prefix Sums Over the Doubled Array | `O(n)` | `O(n)` |
| 3 | Roll One Window, Halve the Work | `O(n)` | `O(1)` |

The code here is the last one, **Roll One Window, Halve the Work**.

## Key insights

- The two halves partition the array, so second = total - first, and 'first \> second' is just '2 \* first \> total' — the second half is never summed.
- Consecutive rotations share all but two elements of the first half, so the window sum rolls in O(1): drop the element that left, add the one that entered.
- Sums reach 10^9 \* 10^5 = 10^14, so total and the window must be 64-bit — a 32-bit accumulator overflows silently and is the most common wrong answer here.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
