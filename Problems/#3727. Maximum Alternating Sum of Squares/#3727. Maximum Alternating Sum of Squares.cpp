// ============================================================
// 3727. Maximum Alternating Sum of Squares
// Difficulty : Medium
// Tags       : Array, Greedy, Sorting
// URL        : https://leetcode.com/problems/maximum-alternating-sum-of-squares/
// ============================================================
class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        // A square forgets its sign, so square every value in place.
        // 40000 squared is 1.6e9, which still fits in an int.
        for (int& x : nums) x *= x;
        sort(nums.begin(), nums.end());
        // ceil(n/2) slots are added and floor(n/2) are subtracted:
        // the smallest squares take the minus slots.
        int half = nums.size() / 2;
        long long ans = 0;
        for (int i = 0; i < (int)nums.size(); ++i)
            ans += i < half ? -(long long)nums[i] : nums[i];
        return ans;
    }
};
