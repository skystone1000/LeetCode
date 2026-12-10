// ============================================================
// 678. Valid Parenthesis String
// Difficulty : Medium
// Tags       : String, Dynamic Programming, Stack, Greedy, Bracket Sequences
// URL        : https://leetcode.com/problems/valid-parenthesis-string/
// ============================================================
class Solution {
public:
    bool checkValidString(string s) {
        int lo = 0, hi = 0;             // fewest / most brackets still open
        for (char c : s) {
            if (c == '(') { ++lo; ++hi; }
            else if (c == ')') { --lo; --hi; }
            else { --lo; ++hi; }        // a star is a closer, an opener, or nothing
            if (hi < 0) return false;    // more closers than anything could open
            lo = max(lo, 0);             // you cannot owe a negative opener
        }
        return lo == 0;                  // zero is reachable, so some reading balances
    }
};
