// =======================================================
// 1844. Replace All Digits with Characters
// Difficulty: Easy
// Tags: String
// URL:
// https://leetcode.com/problems/replace-all-digits-with-characters/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// =======================================================

// -------------------------------------------------------
// Approach 1 of 2: Count Up One Step at a Time
// Time: O(n·d) Space: O(n)
// -------------------------------------------------------
class Solution {
    public String replaceDigits(String s) {
        char[] res = s.toCharArray();
        for (int i = 1; i < res.length; i += 2) {
            char c = res[i - 1];
            int steps = res[i] - '0';
            // move one letter at a time
            for (int k = 0; k < steps; k++) {
                c++;
            }
            res[i] = c;
        }
        return new String(res);
    }
}

// -------------------------------------------------------
// Approach 2 of 2: Character Arithmetic (optimal)
// Time: O(n) Space: O(n)
// -------------------------------------------------------
class Solution {
    public String replaceDigits(String s) {
        char[] res = s.toCharArray();
        for (int i = 1; i < res.length; i += 2) {
            // jump to the shifted letter
            res[i] = (char) (res[i - 1] + (res[i] - '0'));
        }
        return new String(res);
    }
}
