# 2472. Maximum Number of Non-overlapping Palindrome Substrings

**🔴&nbsp;Hard** · Two Pointers · String · Dynamic Programming · Greedy · [LeetCode ↗](https://leetcode.com/problems/maximum-number-of-non-overlapping-palindrome-substrings/)

<a href="https://youtu.be/FAGL6oqipco"><img src="https://i.ytimg.com/vi/FAGL6oqipco/maxresdefault.jpg" alt="Watch the full explainer: Maximum Number of Non-overlapping Palindrome Substrings" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/FAGL6oqipco)** · **[▶ Watch the Short](https://youtu.be/O8zc8iJ6rJA)**

## The problem in short

Pick as many non-overlapping palindromic substrings as possible, each at least k characters long, and return how many you picked.

## Code

**[C++](%232472.%20Maximum%20Number%20of%20Non-overlapping%20Palindrome%20Substrings.cpp)** · **[Java](%232472.%20Maximum%20Number%20of%20Non-overlapping%20Palindrome%20Substrings.java)** · **[Python](%232472.%20Maximum%20Number%20of%20Non-overlapping%20Palindrome%20Substrings.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Palindrome Table + Prefix DP | `O(n^2)` | `O(n^2)` |
| 2 | Only Lengths k and k+1 | `O(n*k)` | `O(n)` |
| 3 | Greedy: Take the Earliest Ending | `O(n*k)` | `O(1)` |

The code here is the last one, **Greedy: Take the Earliest Ending**.

## Key insights

- A palindrome of length at least k always holds a palindrome of length exactly k or k+1 at its centre, so nothing longer is ever needed.
- Because every candidate is one of two lengths, the selection becomes interval scheduling, and taking the earliest-ending candidate is always safe.
- Stopping each expansion the moment the span reaches k bounds a centre's work by k, which is why no palindrome table is ever built.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
