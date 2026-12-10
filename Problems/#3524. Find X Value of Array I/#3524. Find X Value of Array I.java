// ============================================================
// 3524. Find X Value of Array I
// Difficulty : Medium
// Tags       : Array, Math, Dynamic Programming
// URL        : https://leetcode.com/problems/find-x-value-of-array-i/
// ============================================================
class Solution {
    public long[] resultArray(int[] nums, int k) {
        long[] res = new long[k], cur = new long[k], nxt = new long[k];
        for (int v : nums) {
            int r = v % k;                 // only the remainder matters
            Arrays.fill(nxt, 0L);
            for (int x = 0; x < k; x++)    // extend every subarray by v
                nxt[x * r % k] += cur[x];
            nxt[r] += 1;                   // the subarray that is just v
            System.arraycopy(nxt, 0, cur, 0, k);
            for (int x = 0; x < k; x++)    // all of them are answers
                res[x] += cur[x];
        }
        return res;
    }
}
