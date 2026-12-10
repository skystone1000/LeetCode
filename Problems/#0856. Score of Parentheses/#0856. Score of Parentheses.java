// ============================================================
// 856. Score of Parentheses
// Difficulty : Medium
// Tags       : String, Stack, Bracket Sequences
// URL        : https://leetcode.com/problems/score-of-parentheses/
// ============================================================
class Solution {
    public int scoreOfParentheses(String s) {
        int score = 0, depth = 0;
        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == '(') {
                depth++;                       // one level deeper
            } else {
                depth--;                       // closed, so back up one level
                if (s.charAt(i - 1) == '(')    // "()" sits here: a tight pair
                    score += 1 << depth;       // worth 2^depth
            }
        }
        return score;
    }
}
