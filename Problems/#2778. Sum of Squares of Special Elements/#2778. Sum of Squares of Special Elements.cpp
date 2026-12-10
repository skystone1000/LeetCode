// ============================================================
// 2778. Sum of Squares of Special Elements
// Difficulty : Easy
// Tags       : Array, Enumeration
// URL        : https://leetcode.com/problems/sum-of-squares-of-special-elements/
// ============================================================
class Solution {
public:
    int sumOfSquares(vector<int>& nums) {
        int n = nums.size(), total = 0;
        // Divisors of n come in pairs (i, n / i), and the smaller one of
        // every pair is at most sqrt(n). So walk i only while i * i <= n.
        for (int i = 1; i * i <= n; ++i) {
            if (n % i != 0) continue;
            total += nums[i - 1] * nums[i - 1];   // positions are 1-indexed
            int j = n / i;                        // the partner divisor
            if (j != i) total += nums[j - 1] * nums[j - 1];  // square n: once
        }
        return total;
    }
};
