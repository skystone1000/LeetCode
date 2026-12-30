# 2911. Minimum Changes to Make K Semi-palindromes

**🔴&nbsp;Hard** · Two Pointers · String · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/minimum-changes-to-make-k-semi-palindromes/)

## The problem in short

Cut s into k pieces of at least 2 letters and change as few letters as possible so every piece becomes a semi-palindrome.

## Code

**[C++](%232911.%20Minimum%20Changes%20to%20Make%20K%20Semi-palindromes.cpp)** · **[Java](%232911.%20Minimum%20Changes%20to%20Make%20K%20Semi-palindromes.java)** · **[Python](%232911.%20Minimum%20Changes%20to%20Make%20K%20Semi-palindromes.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Split | `O(2ⁿ · n²)` | `O(k)` |
| 2 | Remember Every Answer | `O(n³ log n)` | `O(n²)` |
| 3 | Fill the Table | `O(n³ log n)` | `O(n²)` |

Each file has every approach, in this order.

## Key insights

- A piece's cost depends only on the piece, so price every substring once and reuse it.
- For each divisor d, group r holds positions r, r + d, r + 2d, and each mismatched pair in a group costs one change.
- t\[i\]\[p\] = min over j of t\[j\]\[p - 1\] + price\[j\]\[i - 1\]: the recursion f(i, p) with its answers stored in a table.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
