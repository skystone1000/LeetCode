# =========================================================
# 672. Bulb Switcher II
# Difficulty: Medium
# Tags: Math, Bit Manipulation, Depth-First Search,
# Breadth-First Search
# URL: https://leetcode.com/problems/bulb-switcher-ii/
# 3 approaches, brute force -> optimal. Each block below is
# a complete class Solution: paste ONE of them into
# LeetCode.
# =========================================================

# ---------------------------------------------------------
# Approach 1 of 3: Simulate Press by Press
# Time: O(presses · n) Space: O(n)
# ---------------------------------------------------------
class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        # every status reachable so far
        seen = {tuple([1] * n)}
        for _ in range(presses):
            nxt = set()
            for state in seen:
                # try each of the four buttons
                for button in range(4):
                    bulbs = list(state)
                    for j in range(1, n + 1):
                        if self.flips(button, j):
                            bulbs[j - 1] = 1 - bulbs[j - 1]
                    nxt.add(tuple(bulbs))
            seen = nxt
        return len(seen)

    def flips(self, button: int, j: int) -> bool:
        # does this button flip bulb j?
        if button == 0:
            return True
        if button == 1:
            return j % 2 == 0
        if button == 2:
            return j % 2 == 1
        return j % 3 == 1

# ---------------------------------------------------------
# Approach 2 of 3: Try Every Button Parity
# Time: O(1) Space: O(1)
# ---------------------------------------------------------
class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        # the first three bulbs decide the rest
        m = min(n, 3)
        seen = set()
        # bit b: button b pressed an odd count
        for mask in range(16):
            used = 0
            for b in range(4):
                if mask & (1 << b):
                    used += 1
            # leftover presses must cancel in pairs
            if used > presses or (presses - used) % 2 == 1:
                continue
            bulbs = [1] * m
            for button in range(4):
                if mask & (1 << button):
                    for j in range(1, m + 1):
                        if self.flips(button, j):
                            bulbs[j - 1] = 1 - bulbs[j - 1]
            seen.add(tuple(bulbs))
        return len(seen)

    def flips(self, button: int, j: int) -> bool:
        # does this button flip bulb j?
        if button == 0:
            return True
        if button == 1:
            return j % 2 == 0
        if button == 2:
            return j % 2 == 1
        return j % 3 == 1

# ---------------------------------------------------------
# Approach 3 of 3: Count by Cases (optimal)
# Time: O(1) Space: O(1)
# ---------------------------------------------------------
class Solution:
    def flipLights(self, n: int, presses: int) -> int:
        # no press: one status
        if presses == 0:
            return 1
        # one bulb: on or off
        if n == 1:
            return 2
        # two bulbs: 3, else 4
        if n == 2:
            if presses == 1:
                return 3
            return 4
        # 3+ bulbs: first 3 decide
        if presses == 1:
            return 4
        # all but button 4 alone
        if presses == 2:
            return 7
        return 8
