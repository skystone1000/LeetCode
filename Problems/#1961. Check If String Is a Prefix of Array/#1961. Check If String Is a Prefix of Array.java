// ============================================================
// 1961. Check If String Is a Prefix of Array
// Difficulty: Easy
// Tags: Array, Two Pointers, String
// URL:
// https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ============================================================

// ------------------------------------------------------------
// Approach 1 of 2: Build Each Prefix
// Time: O(m · n) Space: O(n)
// ------------------------------------------------------------
class Solution {
    public boolean isPrefixString(String s, String[] words) {
        StringBuilder built = new StringBuilder();
        for (int k = 0; k < words.length; k++) {
            // glue on the next word
            built.append(words[k]);
            if (built.toString().equals(s)) {
                return true;
            }
            // already as long as s
            if (built.length() >= s.length()) {
                return false;
            }
        }
        return false;
    }
}

// ------------------------------------------------------------
// Approach 2 of 2: One Pointer Through s (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------------------
class Solution {
    public boolean isPrefixString(String s, String[] words) {
        int n = s.length();
        // next character of s to match
        int pos = 0;
        for (int k = 0; k < words.length; k++) {
            String w = words[k];
            for (int c = 0; c < w.length(); c++) {
                // s ran out or differs
                if (pos == n || s.charAt(pos) != w.charAt(c)) {
                    return false;
                }
                pos++;
            }
            // s ends on a word edge
            if (pos == n) {
                return true;
            }
        }
        return false;
    }
}
