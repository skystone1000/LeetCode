// ====================================
// 3360. Stone Removal Game
// Difficulty: Easy
// Tags: Math, Simulation
// URL:
// https://leetcode.com/problems/stone-removal-game/
// 2 approaches, brute force ->
// optimal. Each block below is a
// complete class Solution: paste ONE
// of them into LeetCode.
// ====================================

// ------------------------------------
// Approach 1 of 2: Simulate the Game
// Time: O(1) Space: O(1)
// ------------------------------------
class Solution {
    public boolean canAliceWin(int n) {
        // Alice takes 10
        int take = 10;
        boolean aliceTurn = true;
        while (n >= take) {
            n -= take;
            take--;
            // switch player
            aliceTurn = !aliceTurn;
        }
        // mover has lost
        return !aliceTurn;
    }
}

// ------------------------------------
// Approach 2 of 2: Count the Moves
// (optimal)
// Time: O(1) Space: O(1)
// ------------------------------------
class Solution {
    public boolean canAliceWin(int n) {
        int take = 10;
        int moves = 0;
        // move while we can
        while (n >= take) {
            n -= take;
            take--;
            moves++;
        }
        // odd: Alice won
        return moves % 2 == 1;
    }
}
