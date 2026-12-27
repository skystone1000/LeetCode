# =============================================
# 3894. Traffic Signal Color
# Difficulty: Easy
# Tags: Math, String, Simulation
# URL:
# https://leetcode.com/problems/traffic-signal-color/
# 2 approaches, brute force -> optimal. Each
# block below is a complete class Solution:
# paste ONE of them into LeetCode.
# =============================================

# ---------------------------------------------
# Approach 1 of 2: Lookup Table
# Time: O(T) Space: O(T)
# ---------------------------------------------
class Solution:
    def trafficSignal(self, timer: int) -> str:
        # a label for every timer value
        table = ["Invalid"] * 1001
        table[0] = "Green"
        table[30] = "Orange"
        for t in range(31, 91):
            table[t] = "Red"
        return table[timer]

# ---------------------------------------------
# Approach 2 of 2: Check Each Rule (optimal)
# Time: O(1) Space: O(1)
# ---------------------------------------------
class Solution:
    def trafficSignal(self, timer: int) -> str:
        if timer == 0:
            return "Green"
        if timer == 30:
            return "Orange"
        # above 30 and at most 90
        if timer > 30 and timer <= 90:
            return "Red"
        # no rule matched
        return "Invalid"
