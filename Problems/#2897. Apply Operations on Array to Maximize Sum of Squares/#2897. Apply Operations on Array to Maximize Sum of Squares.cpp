// ============================================================
// 2897. Apply Operations on Array to Maximize Sum of Squares
// Difficulty : Hard
// Tags       : Array, Hash Table, Greedy, Bit Manipulation
// URL        : https://leetcode.com/problems/apply-operations-on-array-to-maximize-sum-of-squares/
// ============================================================
class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        const long long MOD = 1e9 + 7;
        // The operation only moves set bits from one number to another, so
        // the count of numbers holding each bit never changes. Count them.
        int cnt[31] = {};
        for (int x : nums)
            for (int b = 0; b < 31; ++b)
                if (x >> b & 1) ++cnt[b];
        long long ans = 0;
        // Build the k largest numbers one at a time: each takes one set bit
        // from every column that still has one. Squares reward the biggest.
        for (int t = 0; t < k; ++t) {
            long long x = 0;
            for (int b = 0; b < 31; ++b)
                if (cnt[b] > 0) { --cnt[b]; x |= 1LL << b; }
            ans = (ans + x * x % MOD) % MOD;     // x < 2^31, so x * x fits
        }
        return (int)ans;
    }
};
