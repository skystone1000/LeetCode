// ============================================================
// 856. Score of Parentheses
// Difficulty : Medium
// Tags       : String, Stack, Bracket Sequences
// URL        : https://leetcode.com/problems/score-of-parentheses/
// ============================================================
class Solution {
public:
    int scoreOfParentheses(string s) {
        int score = 0, depth = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            if (s[i] == '(') {
                ++depth;                     // one level deeper
            } else {
                --depth;                     // closed, so back up one level
                if (s[i - 1] == '(')         // "()" sits here: a tight pair
                    score += 1 << depth;     // worth 2^depth
            }
        }
        return score;
    }
};
