# 2086. Minimum Number of Food Buckets to Feed the Hamsters

**🟡&nbsp;Medium** · String · Dynamic Programming · Greedy · [LeetCode ↗](https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/)

<a href="https://youtu.be/XBws1VNAZfA"><img src="https://i.ytimg.com/vi/XBws1VNAZfA/maxresdefault.jpg" alt="Watch the full explainer: Minimum Number of Food Buckets to Feed the Hamsters" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/XBws1VNAZfA)** · **[▶ Watch the Short](https://youtu.be/N-mAnRcfJeg)**

## The problem in short

Place the fewest food buckets on empty spots so every hamster has a bucket directly left or right of it, or return -1.

## Code

**[C++](%232086.%20Minimum%20Number%20of%20Food%20Buckets%20to%20Feed%20the%20Hamsters.cpp)** · **[Java](%232086.%20Minimum%20Number%20of%20Food%20Buckets%20to%20Feed%20the%20Hamsters.java)** · **[Python](%232086.%20Minimum%20Number%20of%20Food%20Buckets%20to%20Feed%20the%20Hamsters.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Placement | `O(2^n · n)` | `O(n)` |
| 2 | Greedy, Right Side First | `O(n)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- A bucket placed between two hamsters feeds both, so the right side of a hamster is never a worse choice than its left.
- After a bucket goes on the right of index i, the hamster at i + 2 is already fed, so the scan jumps to i + 3.
- It is impossible only when some hamster has no empty spot on either side.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
