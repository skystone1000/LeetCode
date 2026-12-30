# 3551. Minimum Swaps to Sort by Digit Sum

**🟡&nbsp;Medium** · Array · Hash Table · Sorting · [LeetCode ↗](https://leetcode.com/problems/minimum-swaps-to-sort-by-digit-sum/)

<a href="https://youtu.be/uGDUuWos1Zc"><img src="https://i.ytimg.com/vi/uGDUuWos1Zc/maxresdefault.jpg" alt="Watch the full explainer: Minimum Swaps to Sort by Digit Sum" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/uGDUuWos1Zc)** · **[▶ Watch the Short](https://youtu.be/9JatyijYvdY)**

## The problem in short

Sort by digit sum, smaller value first on ties. Return the fewest swaps to get there.

## Code

**[C++](%233551.%20Minimum%20Swaps%20to%20Sort%20by%20Digit%20Sum.cpp)** · **[Java](%233551.%20Minimum%20Swaps%20to%20Sort%20by%20Digit%20Sum.java)** · **[Python](%233551.%20Minimum%20Swaps%20to%20Sort%20by%20Digit%20Sum.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Swap Each Slot Into Place | `O(n²)` | `O(n)` |
| 2 | Count the Cycles | `O(n log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- The target order is given, so sorting once turns the problem into a permutation: every index has one seat its value must reach.
- A permutation splits into cycles, and a cycle of k values needs exactly k - 1 swaps, since one swap adds at most one cycle.
- So the answer is n minus the number of cycles, counted in one pass with a seen array.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
