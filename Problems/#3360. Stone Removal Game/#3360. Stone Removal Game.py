# ========================================
# 3360. Stone Removal Game
# Difficulty: Easy
# Tags: Math, Simulation
# URL:
# https://leetcode.com/problems/stone-removal-game/
# 2 approaches, brute force -> optimal.
# Each block below is a complete class
# Solution: paste ONE of them into
# LeetCode.
# ========================================

# ----------------------------------------
# Approach 1 of 2: Simulate the Game
# Time: O(1) Space: O(1)
# ----------------------------------------
class Solution:
    def canAliceWin(self, n: int) -> bool:
        # Alice takes 10
        take = 10
        alice_turn = True
        while n >= take:
            n -= take
            take -= 1
            # switch player
            alice_turn = not alice_turn
        # mover has lost
        return not alice_turn

# ----------------------------------------
# Approach 2 of 2: Count the Moves
# (optimal)
# Time: O(1) Space: O(1)
# ----------------------------------------
class Solution:
    def canAliceWin(self, n: int) -> bool:
        take = 10
        moves = 0
        # move while we can
        while n >= take:
            n -= take
            take -= 1
            moves += 1
        # odd: Alice won
        return moves % 2 == 1
