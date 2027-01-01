# 1524. Number of Sub-arrays With Odd Sum

**🟡&nbsp;Medium** · Array · Math · Dynamic Programming · Prefix Sum · [LeetCode ↗](https://leetcode.com/problems/number-of-sub-arrays-with-odd-sum/)

<a href="https://youtu.be/Z8LjBh79bvY"><img src="https://i.ytimg.com/vi/Z8LjBh79bvY/maxresdefault.jpg" alt="Watch the full explainer: Number of Sub-arrays With Odd Sum" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/Z8LjBh79bvY)** · **[▶ Watch the Short](https://youtu.be/NOMfeLUy15E)**

## The problem in short

Count how many contiguous subarrays of arr add up to an odd number, modulo 10^9 + 7.

## Code

**[C++](%231524.%20Number%20of%20Sub-arrays%20With%20Odd%20Sum.cpp)** · **[Java](%231524.%20Number%20of%20Sub-arrays%20With%20Odd%20Sum.java)** · **[Python](%231524.%20Number%20of%20Sub-arrays%20With%20Odd%20Sum.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Every Subarray | `O(n²)` | `O(1)` |
| 2 | Count Odd and Even Prefixes | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The sum of arr\[i..j\] is prefix\[j + 1\] - prefix\[i\], so it is odd exactly when those two prefix sums have different parity.
- Only the parity of each prefix matters, so two counters replace the whole prefix array.
- The empty prefix counts as one even prefix, which is what lets a subarray start at index 0.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
