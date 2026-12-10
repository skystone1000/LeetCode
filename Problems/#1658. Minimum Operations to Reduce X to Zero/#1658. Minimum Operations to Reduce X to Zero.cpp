// ============================================================
// 1658. Minimum Operations to Reduce X to Zero
// Difficulty : Medium
// Tags       : Array, Hash Table, Binary Search, Sliding Window, Prefix Sum
// URL        : https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/
// ============================================================
class Solution {
public:
    int minOperations(vector<int>& nums, int x) {
        int n = nums.size();
        // Removing a prefix and a suffix summing to x is the same as KEEPING a
        // contiguous middle block that sums to total - x. Fewest removed means
        // longest kept, so hunt for the widest window at that fixed total.
        long long target = accumulate(nums.begin(), nums.end(), 0LL) - x;
        if (target < 0) return -1;   // the whole array is smaller than x
        if (target == 0) return n;   // keep nothing: every element must go
        int best = -1, left = 0;
        long long sum = 0;
        for (int right = 0; right < n; ++right) {
            sum += nums[right];                          // widen on the right
            while (sum > target) sum -= nums[left++];    // all values positive
            if (sum == target) best = max(best, right - left + 1);
        }
        return best < 0 ? -1 : n - best;
    }
};
