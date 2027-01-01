# 2914. Minimum Number of Changes to Make Binary String Beautiful

**🟡&nbsp;Medium** · String · [LeetCode ↗](https://leetcode.com/problems/minimum-number-of-changes-to-make-binary-string-beautiful/)

<a href="https://youtu.be/1yOZmGEf4QE"><img src="https://i.ytimg.com/vi/1yOZmGEf4QE/maxresdefault.jpg" alt="Watch the full explainer: Minimum Number of Changes to Make Binary String Beautiful" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/1yOZmGEf4QE)** · **[▶ Watch the Short](https://youtu.be/FG6G0zW_ljE)**

## The problem in short

Change the fewest characters so the binary string splits into even-length blocks that each hold only 0s or only 1s.

## Code

**[C++](%232914.%20Minimum%20Number%20of%20Changes%20to%20Make%20Binary%20String%20Beautiful.cpp)** · **[Java](%232914.%20Minimum%20Number%20of%20Changes%20to%20Make%20Binary%20String%20Beautiful.java)** · **[Python](%232914.%20Minimum%20Number%20of%20Changes%20to%20Make%20Binary%20String%20Beautiful.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Grow Even Runs | `O(n)` | `O(n)` |
| 2 | Check Every Pair | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Every even block of equal characters splits into blocks of exactly 2, so only pairs matter.
- The pairs start at even indices and are independent: a mixed pair costs exactly 1 change.
- One pass with i += 2 counts the mixed pairs in O(n) time and O(1) space.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
