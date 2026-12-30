# 2897. Apply Operations on Array to Maximize Sum of Squares

**🔴&nbsp;Hard** · Array · Hash Table · Greedy · Bit Manipulation · [LeetCode ↗](https://leetcode.com/problems/apply-operations-on-array-to-maximize-sum-of-squares/)

<a href="https://youtu.be/TFcWyPU_8Pc"><img src="https://i.ytimg.com/vi/TFcWyPU_8Pc/maxresdefault.jpg" alt="Watch the full explainer: Apply Operations on Array to Maximize Sum of Squares" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/TFcWyPU_8Pc)** · **[▶ Watch the Short](https://youtu.be/jC6-Diln56o)**

## The problem in short

Any two numbers can trade bits: one keeps the shared bits, the other gets all of them. Maximize the sum of the k largest squares.

## Code

**[C++](%232897.%20Apply%20Operations%20on%20Array%20to%20Maximize%20Sum%20of%20Squares.cpp)** · **[Java](%232897.%20Apply%20Operations%20on%20Array%20to%20Maximize%20Sum%20of%20Squares.java)** · **[Python](%232897.%20Apply%20Operations%20on%20Array%20to%20Maximize%20Sum%20of%20Squares.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Run the Operation on Every Pair | `O(n²)` | `O(1)` |
| 2 | Count Bits, Then Stack Them | `O(n + k)` | `O(1)` |

The code here is the last one, **Count Bits, Then Stack Them**.

## Key insights

- The operation only moves bits: a bit set in exactly one of the two numbers ends up in the second, and shared bits stay in both, so every column keeps its count of ones.
- Any arrangement of those counts is reachable, so the question becomes how to spread a fixed supply of bits across k numbers.
- Moving a bit from a smaller number to a larger one always raises the sum of squares, so the best plan stacks every bit into the biggest numbers first.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
