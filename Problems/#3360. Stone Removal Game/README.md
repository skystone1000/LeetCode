# 3360. Stone Removal Game

**🟢&nbsp;Easy** · Math · Simulation · [LeetCode ↗](https://leetcode.com/problems/stone-removal-game/)

<a href="https://youtu.be/efoNecCJVy4"><img src="https://i.ytimg.com/vi/efoNecCJVy4/maxresdefault.jpg" alt="Watch the full explainer: Stone Removal Game" width="560"></a>

**[▶ Watch the full explainer](https://youtu.be/efoNecCJVy4)** · **[▶ Watch the Short](https://youtu.be/5_mk6-Uu3gI)**

## The problem in short

Players remove 10, 9, 8 … stones in turn; whoever cannot remove the required count loses. Decide if Alice, moving first, wins.

## Code

**[C++](%233360.%20Stone%20Removal%20Game.cpp)** · **[Java](%233360.%20Stone%20Removal%20Game.java)** · **[Python](%233360.%20Stone%20Removal%20Game.py)**

## Approaches, brute force to optimal

| | Approach | Time | Space |
|---|---|---|---|
| 1 | Simulate the Game | `O(1)` | `O(1)` |
| 2 | Count the Moves | `O(1)` | `O(1)` |

Each file has every approach, in this order.

## Key insights

- The player who cannot move loses, so whoever makes the last move wins.
- Alice makes every odd-numbered move, so she wins exactly when the total number of moves is odd.
- The removals run 10, 9, 8 …, so at most ten moves fit and the loop is constant time.

---

[← All problems](../README.md) · [YouTube channel](https://www.youtube.com/@skystone1000)
