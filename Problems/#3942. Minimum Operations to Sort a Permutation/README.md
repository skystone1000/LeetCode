# 3942. Minimum Operations to Sort a Permutation

**🟡&nbsp;Medium** · Array · [LeetCode ↗](https://leetcode.com/problems/minimum-operations-to-sort-a-permutation/)

<a href="https://youtu.be/r-uye85NVxM"><img src="https://i.ytimg.com/vi/r-uye85NVxM/maxresdefault.jpg" alt="Watch the full explainer: Minimum Operations to Sort a Permutation" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/r-uye85NVxM)** · **[▶ Watch the Short](https://youtu.be/BqhH6mXo7OQ)**

## The problem in short

Using only full reversals and left rotations by one, find the fewest moves that sort a permutation of 0 to n - 1, or return -1.

## Code

**[C++](%233942.%20Minimum%20Operations%20to%20Sort%20a%20Permutation.cpp)** · **[Java](%233942.%20Minimum%20Operations%20to%20Sort%20a%20Permutation.java)** · **[Python](%233942.%20Minimum%20Operations%20to%20Sort%20a%20Permutation.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | BFS Over Whole Arrays | `O(n²)` | `O(n²)` |
| 2 | BFS Over Two-Number States | `O(n)` | `O(n)` |
| 3 | Count by Case | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Reversing and rotating only ever produce rotations of nums or rotations of its reverse, so at most 2n arrays are reachable.
- The array can be sorted exactly when every neighbour, wrapping around, is one more than the last, or every one is one less.
- Each case has two short routes to sorted, so the answer is the cheaper of a few simple counts.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
