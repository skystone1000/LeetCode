# 1201. Ugly Number III

**🟡&nbsp;Medium** · Math · Binary Search · Combinatorics · Number Theory · Least Common Multiple · Euclidean Algorithm · Greatest Common Divisor · Inclusion-Exclusion Principle · [LeetCode ↗](https://leetcode.com/problems/ugly-number-iii/)

<a href="https://youtu.be/bE5CpTTLkO4"><img src="https://i.ytimg.com/vi/bE5CpTTLkO4/maxresdefault.jpg" alt="Watch the full explainer: Ugly Number III" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/bE5CpTTLkO4)** · **[▶ Watch the Short](https://youtu.be/W65oJYdMVkE)**

## The problem in short

Return the n-th positive integer divisible by `a`, b or c — binary search the answer, counting with inclusion-exclusion.

## Code

**[C++](%231201.%20Ugly%20Number%20III.cpp)** · **[Java](%231201.%20Ugly%20Number%20III.java)** · **[Python](%231201.%20Ugly%20Number%20III.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Count Up One by One | `O(answer)` | `O(1)` |
| 2 | Binary Search + Inclusion-Exclusion | `O(log M)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- Counting the ugly numbers up to x takes seven divisions: add the three singles, subtract the three pair LCMs, add back the triple LCM.
- That count never decreases as x grows, so the answer is the first x whose count reaches n — a binary search.
- Overlaps use the least common multiple, not the product: with 2 and 4, the shared multiples are the multiples of 4.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
