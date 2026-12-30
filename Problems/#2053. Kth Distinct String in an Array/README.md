# 2053. Kth Distinct String in an Array

**🟢&nbsp;Easy** · Array · Hash Table · String · Counting · [LeetCode ↗](https://leetcode.com/problems/kth-distinct-string-in-an-array/)

## The problem in short

Return the k-th string, in list order, that appears exactly once in the array, or an empty string if there are fewer.

## Code

**[C++](%232053.%20Kth%20Distinct%20String%20in%20an%20Array.cpp)** · **[Java](%232053.%20Kth%20Distinct%20String%20in%20an%20Array.java)** · **[Python](%232053.%20Kth%20Distinct%20String%20in%20an%20Array.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Recount Every String | `O(n^2 · m)` | `O(1)` |
| 2 | Count Once, Then Walk | `O(n · m)` | `O(n · m)` |

Each file has every approach, in this order.

## Key insights

- Whether a string is distinct depends on the whole list, so count everything before deciding anything.
- The order of the answer is the order of the list, so the second pass walks the original array, not the map.
- Counting down k as distinct strings appear finds the k-th one without storing a list of them.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
