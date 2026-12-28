# ===================================================================
# 3964. Minimum Lights to Illuminate a Road
# Difficulty: Medium
# Tags: Array, Prefix Sum
# URL:
# https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ===================================================================

# -------------------------------------------------------------------
# Approach 1 of 2: Paint Every Range
# Time: O(n^2) Space: O(n)
# -------------------------------------------------------------------
class Solution:
    def minLights(self, lights: list[int]) -> int:
        n = len(lights)
        lit = [False] * n
        # paint every bulb's range one spot at a time
        for i in range(n):
            v = lights[i]
            if v > 0:
                for p in range(max(0, i - v), min(n - 1, i + v) + 1):
                    lit[p] = True
        count = 0
        # last spot our new bulbs light
        last = -1
        for i in range(n):
            if not lit[i] and i > last:
                # add a bulb at i + 1
                count += 1
                last = i + 2
        return count

# -------------------------------------------------------------------
# Approach 2 of 2: Difference Array and Greedy (optimal)
# Time: O(n) Space: O(n)
# -------------------------------------------------------------------
class Solution:
    def minLights(self, lights: list[int]) -> int:
        n = len(lights)
        # +1 at a range start, -1 after its end
        diff = [0] * (n + 1)
        for i in range(n):
            v = lights[i]
            if v > 0:
                diff[max(0, i - v)] += 1
                diff[min(n - 1, i + v) + 1] -= 1
        count = 0
        run = 0
        # last spot our new bulbs light
        last = -1
        for i in range(n):
            # run counts bulbs lighting spot i
            run += diff[i]
            if run == 0 and i > last:
                # add a bulb at i + 1
                count += 1
                last = i + 2
        return count
