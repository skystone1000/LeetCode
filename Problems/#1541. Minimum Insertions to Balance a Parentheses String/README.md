# 1541. Minimum Insertions to Balance a Parentheses String

**🟡&nbsp;Medium** · String · Stack · Greedy · Bracket Sequences · [LeetCode ↗](https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/)

<a href="https://youtu.be/68iZkcfJJhY"><img src="https://i.ytimg.com/vi/68iZkcfJJhY/maxresdefault.jpg" alt="Watch the full explainer: Minimum Insertions to Balance a Parentheses String" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/68iZkcfJJhY)** · **[▶ Watch the Short](https://youtu.be/hlDd4-wy4lQ)**

## The problem in short

Every opening bracket must be closed by two touching closers; insert the fewest brackets that balance the string.

## Code

**[C++](%231541.%20Minimum%20Insertions%20to%20Balance%20a%20Parentheses%20String.cpp)** · **[Java](%231541.%20Minimum%20Insertions%20to%20Balance%20a%20Parentheses%20String.java)** · **[Python](%231541.%20Minimum%20Insertions%20to%20Balance%20a%20Parentheses%20String.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | A Stack of Openers | `O(n)` | `O(n)` |
| 2 | Count Openers, Read Pairs | `O(n)` | `O(1)` |
| 3 | Count the Closers Owed | `O(n)` | `O(1)` |

The code here is the last one, **Count the Closers Owed**.

## Key insights

- Only one number matters at any moment: how many closers the openers so far are still waiting for, because every opener is interchangeable with every other.
- Closers must come in touching pairs, so an odd count of closers owed when an opener arrives means a closer is stranded on its own, and its twin has to be inserted right there, before the opener breaks the pair apart.
- A closer that arrives with nothing owed can always be rescued by inserting one opener in front of it, and that opener immediately owes one more closer, which keeps the count honest.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
