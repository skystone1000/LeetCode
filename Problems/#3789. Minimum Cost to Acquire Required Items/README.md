# 3789. Minimum Cost to Acquire Required Items

**🟡&nbsp;Medium** · Math · Greedy · [LeetCode ↗](https://leetcode.com/problems/minimum-cost-to-acquire-required-items/)

<a href="https://youtu.be/WGQJI1Lea5c"><img src="https://i.ytimg.com/vi/WGQJI1Lea5c/maxresdefault.jpg" alt="Watch the full explainer: Minimum Cost to Acquire Required Items" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/WGQJI1Lea5c)** · **[▶ Watch the Short](https://youtu.be/nNLYIXVQuVQ)**

## The problem in short

Buy single items for one need, or a type 3 item that covers both. Meet both needs at the minimum total cost.

## Code

**[C++](%233789.%20Minimum%20Cost%20to%20Acquire%20Required%20Items.cpp)** · **[Java](%233789.%20Minimum%20Cost%20to%20Acquire%20Required%20Items.java)** · **[Python](%233789.%20Minimum%20Cost%20to%20Acquire%20Required%20Items.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Combo Count | `O(max(need1, need2))` | `O(1)` |
| 2 | Greedy Unit Prices | `O(1)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A unit both needs share is cheapest as one type 3 item or one of each single item, whichever costs less.
- Needs are at least, not exactly, so a leftover unit may still be cheaper as a type 3 item.
- Once each unit has a price, the answer is three multiplications, with no loop at all.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
