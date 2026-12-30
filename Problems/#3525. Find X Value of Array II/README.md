# 3525. Find X Value of Array II

**🔴&nbsp;Hard** · Array · Math · Segment Tree · [LeetCode ↗](https://leetcode.com/problems/find-x-value-of-array-ii/)

<a href="https://youtu.be/EAJGlry0Jnk"><img src="https://i.ytimg.com/vi/EAJGlry0Jnk/maxresdefault.jpg" alt="Watch the full explainer: Find X Value of Array II" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/EAJGlry0Jnk)** · **[▶ Watch the Short](https://youtu.be/HspR2gp8i5I)**

## The problem in short

Each query edits an element, drops a prefix, then counts the prefixes leaving x.

## Code

**[C++](%233525.%20Find%20X%20Value%20of%20Array%20II.cpp)** · **[Java](%233525.%20Find%20X%20Value%20of%20Array%20II.java)** · **[Python](%233525.%20Find%20X%20Value%20of%20Array%20II.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Rescan the Suffix Every Query | `O(q * n)` | `O(1)` |
| 2 | Segment Tree of Prefix Tallies | `O((n + q log n) * k)` | `O(n * k)` |

The code here is the last one, **Segment Tree of Prefix Tallies**.

## Key insights

- Removing a suffix while the array stays non-empty is exactly the same choice as keeping a non-empty prefix, so every query is a question about the prefixes of one suffix of the array.
- You cannot divide the unwanted prefix back out of a total product: modular division needs an inverse, and the moment an element shares a factor with k the product collapses to zero and the information is gone. The structure has to recombine ranges rather than subtract them.
- Because k is at most five, a whole tally of prefix remainders fits in a node — and the merge is associative but NOT commutative, since a prefix crossing into the right child carries the left child's entire product with it.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
