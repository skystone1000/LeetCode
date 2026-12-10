// ============================================================
// 1614. Maximum Nesting Depth of the Parentheses
// Difficulty : Easy
// Tags       : String, Stack, Bracket Sequences
// URL        : https://leetcode.com/problems/maximum-nesting-depth-of-the-parentheses/
// ============================================================
class Solution {
    public int maxDepth(String s) {
        int depth = 0;                     // pairs open right now
        int best = 0;                      // deepest we have ever been
        for (char c : s.toCharArray()) {
            if (c == '(') {                // one more pair is live
                depth++;
                best = Math.max(best, depth);
            } else if (c == ')') {         // that pair just closed
                depth--;
            }
            // digits and operators sit inside a pair, they never open one
        }
        return best;
    }
}
