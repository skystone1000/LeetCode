// ============================================================
// 4043. Count Rotations With Exactly K Equal Adjacent Pairs
// Difficulty : Easy
// Tags       : String, Counting, Math
// URL        : https://leetcode.com/problems/count-rotations-with-exactly-k-equal-adjacent-pairs/
// ============================================================
class Solution {
    public int countRotations(String s, int k) {
        int n = s.length(), c = 0;
        // c = adjacent-equal pairs on the CIRCLE: last char wraps to first.
        for (int i = 0; i < n; i++)
            if (s.charAt(i) == s.charAt((i + 1) % n)) c++;
        // Cutting the circle deletes exactly one pair, so a rotation
        // scores c (cut an unequal pair) or c-1 (cut an equal one).
        if (k == c)     return n - c;   // cuts landing on an unequal pair
        if (k == c - 1) return c;       // cuts breaking an equal pair
        return 0;                       // nothing else is reachable
    }
}
