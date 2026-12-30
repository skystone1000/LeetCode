# 1520. Maximum Number of Non-Overlapping Substrings

**🔴&nbsp;Hard** · Hash Table · String · Greedy · Sorting · [LeetCode ↗](https://leetcode.com/problems/maximum-number-of-non-overlapping-substrings/)

<a href="https://youtu.be/-qqsMqea9AE"><img src="https://i.ytimg.com/vi/-qqsMqea9AE/maxresdefault.jpg" alt="Watch the full explainer: Maximum Number of Non-Overlapping Substrings" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/-qqsMqea9AE)** · **[▶ Watch the Short](https://youtu.be/YGQ6nX6Q6Us)**

## The problem in short

Cut a lowercase string into as many non-overlapping pieces as possible, where any piece holding a letter must hold every copy of it.

## Code

**[C++](%231520.%20Maximum%20Number%20of%20Non-Overlapping%20Substrings.cpp)** · **[Java](%231520.%20Maximum%20Number%20of%20Non-Overlapping%20Substrings.java)** · **[Python](%231520.%20Maximum%20Number%20of%20Non-Overlapping%20Substrings.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Brute Force: Every Substring, Every Selection | `O(n^3)` | `O(n^2)` |
| 2 | Twenty-six Candidates, Then Sort and Take | `O(26n)` | `O(1)` |
| 3 | One Left-to-Right Sweep, No Sort | `O(26n)` | `O(1)` |

The code here is the last one, **One Left-to-Right Sweep, No Sort**.

## Key insights

- Two valid substrings can never partially overlap - one is nested inside the other, or they are disjoint - which is what makes a greedy correct here.
- A valid substring always begins at the first occurrence of some letter, so the candidate list is capped at twenty-six however long the string grows.
- Because the candidates come out in index order, a nested one simply replaces the piece it sits inside, and that single line is the minimum-total-length tie-break.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
