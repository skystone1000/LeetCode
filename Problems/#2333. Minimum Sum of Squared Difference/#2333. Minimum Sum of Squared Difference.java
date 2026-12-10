// ============================================================
// 2333. Minimum Sum of Squared Difference
// Difficulty : Medium
// Tags       : Array, Binary Search, Greedy, Sorting, Heap (Priority Queue)
// URL        : https://leetcode.com/problems/minimum-sum-of-squared-difference/
// ============================================================
class Solution {
    public long minSumSquareDiff(int[] nums1, int[] nums2, int k1, int k2) {
        long[] cnt = new long[100001];          // cnt[g]: how many gaps of size g
        for (int i = 0; i < nums1.length; i++)
            cnt[Math.abs(nums1[i] - nums2[i])]++;
        long k = (long) k1 + k2;                // either array shrinks the same gap
        for (int g = 100000; g > 0 && k > 0; g--) {
            long m = Math.min(cnt[g], k);       // lower m of them by one
            cnt[g] -= m;
            cnt[g - 1] += m;
            k -= m;
        }
        long sum = 0;
        for (int g = 1; g <= 100000; g++)
            sum += cnt[g] * g * g;              // square by bucket
        return sum;
    }
}
