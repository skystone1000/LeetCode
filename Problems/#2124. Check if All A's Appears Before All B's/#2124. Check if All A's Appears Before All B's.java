// ============================================================
// 2124. Check if All A's Appears Before All B's
// Difficulty: Easy
// Tags: String
// URL:
// https://leetcode.com/problems/check-if-all-as-appears-before-all-bs/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ============================================================

// ------------------------------------------------------------
// Approach 1 of 2: Check Every Pair
// Time: O(n²) Space: O(1)
// ------------------------------------------------------------
class Solution {
    public boolean checkString(String s) {
        int n = s.length();
        // try every pair i before j
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                // a 'b' with an 'a' after it
                if (s.charAt(i) == 'b' && s.charAt(j) == 'a') {
                    return false;
                }
            }
        }
        return true;
    }
}

// ------------------------------------------------------------
// Approach 2 of 2: Check Neighbours (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------------------
class Solution {
    public boolean checkString(String s) {
        // check each neighbouring pair
        for (int i = 1; i < s.length(); i++) {
            // a 'b' right before an 'a'
            if (s.charAt(i - 1) == 'b' && s.charAt(i) == 'a') {
                return false;
            }
        }
        return true;
    }
}
