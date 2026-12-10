// ============================================================
// 2333. Minimum Sum of Squared Difference
// Difficulty : Medium
// Tags       : Array, Binary Search, Greedy, Sorting, Heap (Priority Queue)
// URL        : https://leetcode.com/problems/minimum-sum-of-squared-difference/
// ============================================================
class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2) {
        vector<long long> cnt(100001, 0);         // cnt[g]: how many gaps of size g
        for (int i = 0; i < nums1.size(); ++i)
            ++cnt[abs(nums1[i] - nums2[i])];
        long long k = (long long)k1 + k2;         // either array shrinks the same gap
        for (int g = 100000; g > 0 && k > 0; --g) {
            long long m = min(cnt[g], k);         // lower m of them by one
            cnt[g] -= m;
            cnt[g - 1] += m;
            k -= m;
        }
        long long sum = 0;
        for (long long g = 1; g <= 100000; ++g)
            sum += cnt[g] * g * g;                // square by bucket
        return sum;
    }
};
