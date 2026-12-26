# ============================================================
# 3842. Toggle Light Bulbs
# Difficulty: Easy
# Tags: Array, Hash Table, Sorting, Simulation
# URL: https://leetcode.com/problems/toggle-light-bulbs/
# 3 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ============================================================

# ------------------------------------------------------------
# Approach 1 of 3: Count Each Bulb
# Time: O(d · n) Space: O(1)
# ------------------------------------------------------------
class Solution:
    def toggleLightBulbs(self, bulbs: list[int]) -> list[int]:
        result = []
        # try every bulb in order
        for b in range(1, 101):
            count = 0
            for x in bulbs:
                if x == b:
                    count += 1
            # an odd count leaves it on
            if count % 2 == 1:
                result.append(b)
        return result

# ------------------------------------------------------------
# Approach 2 of 3: Sort and Count Runs
# Time: O(n log n) Space: O(n)
# ------------------------------------------------------------
class Solution:
    def toggleLightBulbs(self, bulbs: list[int]) -> list[int]:
        # equal numbers end up side by side
        s = sorted(bulbs)
        result = []
        i = 0
        while i < len(s):
            # j moves past this run of equal numbers
            j = i
            while j < len(s) and s[j] == s[i]:
                j += 1
            # an odd run leaves the bulb on
            if (j - i) % 2 == 1:
                result.append(s[i])
            i = j
        return result

# ------------------------------------------------------------
# Approach 3 of 3: Flip a Switch per Bulb (optimal)
# Time: O(n + d) Space: O(d)
# ------------------------------------------------------------
class Solution:
    def toggleLightBulbs(self, bulbs: list[int]) -> list[int]:
        # on[b] is true while bulb b is lit
        on = [False] * 101
        for b in bulbs:
            on[b] = not on[b]
        # read the lit bulbs in order
        result = []
        for b in range(1, 101):
            if on[b]:
                result.append(b)
        return result
