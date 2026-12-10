// ============================================================
// 1541. Minimum Insertions to Balance a Parentheses String
// Difficulty : Medium
// Tags       : String, Stack, Greedy, Bracket Sequences
// URL        : https://leetcode.com/problems/minimum-insertions-to-balance-a-parentheses-string/
// ============================================================
class Solution {
    public int minInsertions(String s) {
        int added = 0, owed = 0;            // owed: closers still due
        for (char c : s.toCharArray()) {
            if (c == '(') {
                if (owed % 2 == 1) {        // a lone ')' is waiting for its twin
                    added++;                // insert it now, before this opener
                    owed--;
                }
                owed += 2;                  // this opener wants "))"
            } else {
                owed--;                     // this closer pays one
                if (owed < 0) {             // nothing was owed
                    added++;                // insert a '(' in front of it
                    owed += 2;              // which owes two, one already paid
                }
            }
        }
        return added + owed;                // settle whatever is still due
    }
}
