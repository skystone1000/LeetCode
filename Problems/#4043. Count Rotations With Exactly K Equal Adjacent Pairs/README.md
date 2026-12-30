# 4043. Count Rotations With Exactly K Equal Adjacent Pairs

**🟢&nbsp;Easy** · String · Sliding Window · Enumeration · [LeetCode ↗](https://leetcode.com/problems/count-rotations-with-exactly-k-equal-adjacent-pairs/)

## The problem in short

Count the cyclic rotations of s whose number of equal adjacent character pairs is exactly k.

## Code

**[C++](%234043.%20Count%20Rotations%20With%20Exactly%20K%20Equal%20Adjacent%20Pairs.cpp)** · **[Java](%234043.%20Count%20Rotations%20With%20Exactly%20K%20Equal%20Adjacent%20Pairs.java)** · **[Python](%234043.%20Count%20Rotations%20With%20Exactly%20K%20Equal%20Adjacent%20Pairs.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Build Every Rotation | `O(n^2)` | `O(n)` |
| 2 | Doubled String, Sliding Window | `O(n)` | `O(n)` |
| 3 | Count the Circle Once | `O(n)` | `O(1)` |

The code here is the last one, **Count the Circle Once**.

## Key insights

- Cutting the circle open at one of n places deletes exactly one adjacent pair, so every rotation scores either c or c-1 and nothing else is reachable.
- Exactly c of the cuts land on an equal pair and score c-1; the other n-c land on an unequal pair and keep the full score c.
- So the answer is n-c when k equals c, c when k equals c-1, and 0 otherwise - one pass over s, and no rotation is ever built.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
