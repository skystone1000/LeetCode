// ==================================================================
// 3561. Resulting String After Adjacent Removals
// Difficulty: Medium
// Tags: String, Stack, Simulation
// URL:
// https://leetcode.com/problems/resulting-string-after-adjacent-removals/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==================================================================

// ------------------------------------------------------------------
// Approach 1 of 2: Simulate the Removals
// Time: O(n²) Space: O(n)
// ------------------------------------------------------------------
class Solution {
    public String resultingString(String s) {
        StringBuilder sb = new StringBuilder(s);
        boolean removed = true;
        // keep going while a pair was removed
        while (removed) {
            removed = false;
            // find the leftmost consecutive pair
            for (int i = 0; i + 1 < sb.length(); i++) {
                int diff = Math.abs(sb.charAt(i) - sb.charAt(i + 1));
                if (diff == 1 || diff == 25) {
                    // delete both letters
                    sb.delete(i, i + 2);
                    removed = true;
                    break;
                }
            }
        }
        return sb.toString();
    }
}

// ------------------------------------------------------------------
// Approach 2 of 2: Stack (optimal)
// Time: O(n) Space: O(n)
// ------------------------------------------------------------------
class Solution {
    public String resultingString(String s) {
        // the kept letters act as a stack
        StringBuilder st = new StringBuilder();
        for (char c : s.toCharArray()) {
            boolean pair = false;
            int n = st.length();
            if (n > 0) {
                int diff = Math.abs(st.charAt(n - 1) - c);
                pair = (diff == 1 || diff == 25);
            }
            // a pair cancels, otherwise keep c
            if (pair) {
                st.deleteCharAt(n - 1);
            } else {
                st.append(c);
            }
        }
        return st.toString();
    }
}
