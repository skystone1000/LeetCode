# 3524. Find X Value of Array I

**🟡&nbsp;Medium** · Array · Math · Dynamic Programming · [LeetCode ↗](https://leetcode.com/problems/find-x-value-of-array-i/)

<a href="https://youtu.be/nqmwIu8VOVA"><img src="https://i.ytimg.com/vi/nqmwIu8VOVA/maxresdefault.jpg" alt="Watch the full explainer: Find X Value of Array I" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/nqmwIu8VOVA)** · **[▶ Watch the Short](https://youtu.be/z98OC8RocsM)**

## The problem in short

Removing a prefix and a suffix leaves a subarray. Count how many subarrays have each possible product remainder mod k.

## Code

**[C++](%233524.%20Find%20X%20Value%20of%20Array%20I.cpp)** · **[Java](%233524.%20Find%20X%20Value%20of%20Array%20I.java)** · **[Python](%233524.%20Find%20X%20Value%20of%20Array%20I.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Multiply Out Every Subarray | `O(n^2)` | `O(k)` |
| 2 | Carry the Remainder Tally Forward | `O(n * k)` | `O(k)` |

The code here is the last one, **Carry the Remainder Tally Forward**.

## Key insights

- Removing a non-overlapping prefix and suffix and keeping the rest is exactly the same thing as choosing one contiguous subarray, so the problem is about subarrays, not about deletions.
- A product's remainder depends only on the remainders of its factors, so a value as large as a billion is worth no more than the one digit it leaves behind modulo k.
- Grouping subarrays by the remainder they end on turns an O(n^2) enumeration into k running tallies, because two subarrays with the same remainder behave identically from here on.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
