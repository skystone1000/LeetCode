// ============================================================
// 3723. Maximize Sum of Squares of Digits
// Difficulty : Medium
// Tags       : Math, Greedy
// URL        : https://leetcode.com/problems/maximize-sum-of-squares-of-digits/
// ============================================================
class Solution {
public:
    string maxSumOfSquares(int num, int sum) {
        // num digits can hold at most 9 each.
        if (sum > 9 * num) return "";
        // Pour the sum into the leftmost digits, nine at a time.
        string ans(num, '0');
        for (int i = 0; i < num; ++i) {
            int d = min(sum, 9);
            ans[i] += d;
            sum -= d;
        }
        return ans;
    }
};
