# 1844. Replace All Digits with Characters

**🟢&nbsp;Easy** · String · [LeetCode ↗](https://leetcode.com/problems/replace-all-digits-with-characters/)

<a href="https://youtu.be/PdCONmUyYWU"><img src="https://i.ytimg.com/vi/PdCONmUyYWU/maxresdefault.jpg" alt="Watch the full explainer: Replace All Digits with Characters" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/PdCONmUyYWU)** · **[▶ Watch the Short](https://youtu.be/rJPBIs2R1tE)**

## The problem in short

Replace each digit with the letter before it shifted forward by that digit, and return the new string.

## Code

**[C++](%231844.%20Replace%20All%20Digits%20with%20Characters.cpp)** · **[Java](%231844.%20Replace%20All%20Digits%20with%20Characters.java)** · **[Python](%231844.%20Replace%20All%20Digits%20with%20Characters.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Count Up One Step at a Time | `O(n·d)` | `O(n)` |
| 2 | Character Arithmetic | `O(n)` | `O(n)` |

Each file has every approach, in this order.

## Key insights

- Only the odd indices change, so the loop starts at 1 and steps by 2.
- A character is a number, so shifting a letter by x is just adding x to it.
- s\[i\] - '0' turns a digit character into its value.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
