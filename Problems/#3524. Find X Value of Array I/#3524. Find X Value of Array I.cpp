// ============================================================
// 3524. Find X Value of Array I
// Difficulty : Medium
// Tags       : Array, Math, Dynamic Programming
// URL        : https://leetcode.com/problems/find-x-value-of-array-i/
// ============================================================
class Solution {
public:
    vector<long long> resultArray(vector<int>& nums, int k) {
        vector<long long> res(k, 0), cur(k, 0), nxt(k, 0);
        for (int v : nums) {
            int r = v % k;                 // only the remainder matters
            fill(nxt.begin(), nxt.end(), 0);
            for (int x = 0; x < k; ++x)    // extend every subarray by v
                nxt[x * r % k] += cur[x];
            nxt[r] += 1;                   // the subarray that is just v
            cur = nxt;
            for (int x = 0; x < k; ++x)    // all of them are answers
                res[x] += cur[x];
        }
        return res;
    }
};
