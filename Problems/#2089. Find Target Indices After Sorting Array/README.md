# 2089. Find Target Indices After Sorting Array

**🟢&nbsp;Easy** · Array · Binary Search · Sorting · [LeetCode ↗](https://leetcode.com/problems/find-target-indices-after-sorting-array/)

<a href="https://youtu.be/9SfO0S8AO3Q"><img src="https://i.ytimg.com/vi/9SfO0S8AO3Q/maxresdefault.jpg" alt="Watch the full explainer: Find Target Indices After Sorting Array" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/9SfO0S8AO3Q)** · **[▶ Watch the Short](https://youtu.be/gVRNOjsdTZY)**

## The problem in short

Sort the array, then return every index where the target sits. Return an empty list if it never appears.

## Code

**[C++](%232089.%20Find%20Target%20Indices%20After%20Sorting%20Array.cpp)** · **[Java](%232089.%20Find%20Target%20Indices%20After%20Sorting%20Array.java)** · **[Python](%232089.%20Find%20Target%20Indices%20After%20Sorting%20Array.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Sort and Scan | `O(n log n)` | `O(1)` |
| 2 | Sort, Then Binary Search | `O(n log n)` | `O(1)` |
| 3 | Count, Don't Sort | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- In sorted order, a value's first index is the number of values smaller than it.
- Equal values sit side by side, so the targets fill one block of consecutive indices.
- Counting answers where the block sits without ever building the sorted array.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
