# 3934. Smallest Unique Subarray

**🔴&nbsp;Hard** · Array · Hash Table · Binary Search · Rolling Hash · Suffix Array · Hash Function · [LeetCode ↗](https://leetcode.com/problems/smallest-unique-subarray/)

<a href="https://youtu.be/25gpZ9zc83g"><img src="https://i.ytimg.com/vi/25gpZ9zc83g/maxresdefault.jpg" alt="Watch the full explainer: Smallest Unique Subarray" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/25gpZ9zc83g)** · **[▶ Watch the Short](https://youtu.be/soVgJrGFwus)**

## The problem in short

Find the shortest subarray that appears exactly once in nums — binary search the length, and check each length with a rolling hash.

## Code

**[C++](%233934.%20Smallest%20Unique%20Subarray.cpp)** · **[Java](%233934.%20Smallest%20Unique%20Subarray.java)** · **[Python](%233934.%20Smallest%20Unique%20Subarray.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Count Every Length | `O(n³)` | `O(n²)` |
| 2 | Binary Search on Length | `O(n log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- If a length-L subarray is unique, extending it gives a unique subarray of length L + 1, so the yes/no answer flips only once.
- That makes the length binary-searchable: about log n checks instead of n.
- A rolling hash turns each window into one number in O(1), so one check is a single O(n) pass with a hash map.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
