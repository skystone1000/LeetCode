# 47. Permutations II

**🟡&nbsp;Medium** · Array · Backtracking · Sorting · [LeetCode ↗](https://leetcode.com/problems/permutations-ii/)

## The problem in short

Return every distinct ordering of a list that may repeat values, without producing the same ordering twice.

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Generate All, Then Deduplicate | `O(n! * n)` | `O(n! * n)` |
| 2 | Count Map: One Branch Per Value | `O(n * n!)` | `O(n)` |
| 3 | Sort, Then Skip Duplicate Branches | `O(n * n!)` | `O(n)` |

These are the approaches in the video. The code here is my older solution, below.

## Key insights

- Duplicate outputs are made at a branch, not discovered at the end. Two branches that place the same VALUE at the same position explore identical subtrees, so the place to stop the repeat is the moment of choice.
- Sorting is not cosmetic. It is what makes equal values adjacent, which is the only reason nums\[i\] == nums\[i-1\] can find a duplicate in constant time instead of a scan.
- Both !used\[i-1\] and used\[i-1\] are correct — each fixes a canonical order within a run of equal values. They differ in WHEN they prune: on eight identical values the first version makes 9 recursive calls and the second makes 2,781, for the same single answer.

## Older solution

From my earlier practice, kept as it was.

- [#0047. Permutations II.cpp](old/%230047.%20Permutations%20II.cpp) (C++)

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
