# 2104. Sum of Subarray Ranges

**🟡&nbsp;Medium** · Array · Stack · Monotonic Stack · [LeetCode ↗](https://leetcode.com/problems/sum-of-subarray-ranges/)

<a href="https://youtu.be/I8aZqngPjHM"><img src="https://i.ytimg.com/vi/I8aZqngPjHM/maxresdefault.jpg" alt="Watch the full explainer: Sum of Subarray Ranges" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/I8aZqngPjHM)** · **[▶ Watch the Short](https://youtu.be/zxJDBDhYIvw)**

## The problem in short

Add up, over every subarray of nums, the largest element minus the smallest element.

## Code

**[C++](%232104.%20Sum%20of%20Subarray%20Ranges.cpp)** · **[Java](%232104.%20Sum%20of%20Subarray%20Ranges.java)** · **[Python](%232104.%20Sum%20of%20Subarray%20Ranges.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Check Every Subarray | `O(n³)` | `O(1)` |
| 2 | Grow From Each Start | `O(n²)` | `O(1)` |
| 3 | Monotonic Stack Counting | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The sum of ranges is the sum of subarray maximums minus the sum of subarray minimums.
- A number is the maximum of (gap to the previous bigger) × (gap to the next bigger) subarrays.
- Negating the array turns every minimum into a maximum, so one stack pass serves both sums.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
