# 3870. Count Commas in Range

**🟢&nbsp;Easy** · Math · [LeetCode ↗](https://leetcode.com/problems/count-commas-in-range/)

## The problem in short

Write out every integer from 1 to n with thousands separators, and count how many commas you used in total.

## Code

**[C++](%233870.%20Count%20Commas%20in%20Range.cpp)** · **[Java](%233870.%20Count%20Commas%20in%20Range.java)** · **[Python](%233870.%20Count%20Commas%20in%20Range.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Format Every Number | `O(n log n)` | `O(1)` |
| 2 | Count Whole Digit Blocks | `O(log n)` | `O(1)` |
| 3 | Count Each Comma Separately | `O(log n)` | `O(1)` |

The code here is the last one, **Count Each Comma Separately**.

## Key insights

- A number's comma count is (digits − 1) / 3, which is the same as counting how many of the thresholds 1000, 1000000, 1000000000 it has passed. That reframing is the whole problem: a comma is a threshold being crossed, not a property of a number.
- Swapping the order of summation turns O(n) into O(log n). Instead of looping over numbers and asking how many commas each one owns, loop over comma positions and ask how many numbers own that one — there are only a handful of positions, and there are up to 100000 numbers.
- With n capped at 10^5 only the first threshold can ever fire, so the entire answer collapses to max(0, n − 999). Writing the loop anyway costs nothing and is the version that still works when the constraint is raised.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
