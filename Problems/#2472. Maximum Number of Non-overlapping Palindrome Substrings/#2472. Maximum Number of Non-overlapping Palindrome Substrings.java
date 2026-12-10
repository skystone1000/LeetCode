// ============================================================
// 2472. Maximum Number of Non-overlapping Palindrome Substrings
// Difficulty : Hard
// Tags       : Two Pointers, String, Dynamic Programming, Greedy
// URL        : https://leetcode.com/problems/maximum-number-of-non-overlapping-palindrome-substrings/
// ============================================================
class Solution {
    public int maxPalindromes(String s, int k) {
        int n = s.length(), ans = 0, start = 0;
        // 2n-1 centres: c even is one character, c odd is the gap between two
        for (int c = 0; c < 2 * n - 1; c++) {
            int l = c / 2, r = l + c % 2;
            while (l >= start && r < n && s.charAt(l) == s.charAt(r)) {
                if (r - l + 1 >= k) {   // shortest valid span, so earliest end
                    ans++;
                    start = r + 1;      // nothing may start before here
                    break;
                }
                l--;
                r++;
            }
        }
        return ans;
    }
}
