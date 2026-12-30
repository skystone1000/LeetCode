# 3871. Count Commas in Range II

**🟡&nbsp;Medium** · Math · [LeetCode ↗](https://leetcode.com/problems/count-commas-in-range-ii/)

## The problem in short

Write out every integer from 1 to n with thousands separators, and count how many commas you used in total.

## Code

**[C++](%233871.%20Count%20Commas%20in%20Range%20II.cpp)** · **[Java](%233871.%20Count%20Commas%20in%20Range%20II.java)** · **[Python](%233871.%20Count%20Commas%20in%20Range%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Format Every Number | `O(n log n)` | `O(1)` |
| 2 | Count Whole Digit Blocks | `O(log n)` | `O(1)` |
| 3 | Count Each Comma Separately | `O(log n)` | `O(1)` |

The code here is the last one, **Count Each Comma Separately**.

## Key insights

- The statement is identical to problem 3870. The only thing that changed is the ceiling on n, and that single change is what kills the brute force - a loop over 10^15 numbers cannot finish no matter how cheap its body is.
- Swapping the order of summation turns O(n) into O(log n). Instead of looping over numbers and asking how many commas each one owns, loop over comma positions and ask how many numbers own that one. There are five positions under this limit and a quadrillion numbers.
- Raising a constraint can force a type change as well as an algorithm change. At n = 10^15 the answer is 3,998,998,998,999,005, so a 32-bit accumulator silently wraps - the C++ and Java signatures both return 64-bit for exactly that reason.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
