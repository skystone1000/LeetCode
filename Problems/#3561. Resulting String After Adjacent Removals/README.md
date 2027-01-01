# 3561. Resulting String After Adjacent Removals

**🟡&nbsp;Medium** · String · Stack · Simulation · [LeetCode ↗](https://leetcode.com/problems/resulting-string-after-adjacent-removals/)

<a href="https://youtu.be/oQsGQ5Qjjs8"><img src="https://i.ytimg.com/vi/oQsGQ5Qjjs8/maxresdefault.jpg" alt="Watch the full explainer: Resulting String After Adjacent Removals" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/oQsGQ5Qjjs8)** · **[▶ Watch the Short](https://youtu.be/-h2x0N3Wi1w)**

## The problem in short

Repeatedly delete the leftmost adjacent pair of alphabet-neighbour letters (z and a count) and return what is left.

## Code

**[C++](%233561.%20Resulting%20String%20After%20Adjacent%20Removals.cpp)** · **[Java](%233561.%20Resulting%20String%20After%20Adjacent%20Removals.java)** · **[Python](%233561.%20Resulting%20String%20After%20Adjacent%20Removals.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate the Removals | `O(n²)` | `O(n)` |
| 2 | Stack | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Two letters pair when their codes differ by 1, or by 25 for the wrap-around z and a.
- A removal only makes the letter before the gap meet the letter after it, and the letter before the gap is always the top of the survivors' stack.
- Each letter is pushed and popped at most once, so the whole string takes O(n) time.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
