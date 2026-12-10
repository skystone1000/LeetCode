// ============================================================
// 2897. Apply Operations on Array to Maximize Sum of Squares
// Difficulty : Hard
// Tags       : Array, Hash Table, Greedy, Bit Manipulation
// URL        : https://leetcode.com/problems/apply-operations-on-array-to-maximize-sum-of-squares/
// ============================================================
class Solution {
    public int maxSum(List<Integer> nums, int k) {
        final long MOD = 1_000_000_007L;
        // The operation only moves set bits from one number to another, so
        // the count of numbers holding each bit never changes. Count them.
        int[] cnt = new int[31];
        for (int x : nums)
            for (int b = 0; b < 31; b++)
                if ((x >> b & 1) == 1) cnt[b]++;
        long ans = 0;
        // Build the k largest numbers one at a time: each takes one set bit
        // from every column that still has one. Squares reward the biggest.
        for (int t = 0; t < k; t++) {
            long x = 0;
            for (int b = 0; b < 31; b++)
                if (cnt[b] > 0) { cnt[b]--; x |= 1L << b; }
            ans = (ans + x * x % MOD) % MOD;     // x < 2^31, so x * x fits
        }
        return (int) ans;
    }
}
