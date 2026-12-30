# 3041. Maximize Consecutive Elements in an Array After Modification

**🔴&nbsp;Hard** · Array · Dynamic Programming · Sorting · [LeetCode ↗](https://leetcode.com/problems/maximize-consecutive-elements-in-an-array-after-modification/)

<a href="https://youtu.be/iNv1kK0r5ZU"><img src="https://i.ytimg.com/vi/iNv1kK0r5ZU/maxresdefault.jpg" alt="Watch the full explainer: Maximize Consecutive Elements in an Array After Modification" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/iNv1kK0r5ZU)** · **[▶ Watch the Short](https://youtu.be/JDoMwT9lR_o)**

## The problem in short

Add at most 1 to any numbers, then select the most elements whose values form one consecutive run when sorted.

## Code

**[C++](%233041.%20Maximize%20Consecutive%20Elements%20in%20an%20Array%20After%20Modification.cpp)** · **[Java](%233041.%20Maximize%20Consecutive%20Elements%20in%20an%20Array%20After%20Modification.java)** · **[Python](%233041.%20Maximize%20Consecutive%20Elements%20in%20an%20Array%20After%20Modification.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Try Every Earlier Number | `O(2ⁿ)` | `O(n)` |
| 2 | Remember Every Answer | `O(n²)` | `O(n)` |
| 3 | Fill the Table | `O(n²)` | `O(n)` |
| 4 | One Count per Value | `O(n log n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- After sorting, every run can be built left to right, each element extending a run made by elements before it.
- Each element has two choices, stay x or become x + 1, so the state is (index, raised).
- Only the best run ending on each value matters: best\[x + 1\] = best\[x\] + 1 before best\[x\] = best\[x - 1\] + 1, so one element is never used twice.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
