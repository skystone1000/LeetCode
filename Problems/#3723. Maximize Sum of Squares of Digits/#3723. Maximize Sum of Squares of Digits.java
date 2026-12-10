// ============================================================
// 3723. Maximize Sum of Squares of Digits
// Difficulty : Medium
// Tags       : Math, Greedy
// URL        : https://leetcode.com/problems/maximize-sum-of-squares-of-digits/
// ============================================================
class Solution {
    public String maxSumOfSquares(int num, int sum) {
        // num digits can hold at most 9 each.
        if (sum > 9L * num) return "";
        // Pour the sum into the leftmost digits, nine at a time.
        char[] ans = new char[num];
        for (int i = 0; i < num; i++) {
            int d = Math.min(sum, 9);
            ans[i] = (char) ('0' + d);
            sum -= d;
        }
        return new String(ans);
    }
}
