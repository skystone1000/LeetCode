// ============================================================
// 3727. Maximum Alternating Sum of Squares
// Difficulty : Medium
// Tags       : Array, Greedy, Sorting
// URL        : https://leetcode.com/problems/maximum-alternating-sum-of-squares/
// ============================================================
class Solution {
    public long maxAlternatingSum(int[] nums) {
        // A square forgets its sign, so square every value in place.
        // 40000 squared is 1.6e9, which still fits in an int.
        for (int i = 0; i < nums.length; i++) nums[i] *= nums[i];
        Arrays.sort(nums);
        // ceil(n/2) slots are added and floor(n/2) are subtracted:
        // the smallest squares take the minus slots.
        int half = nums.length / 2;
        long ans = 0;
        for (int i = 0; i < nums.length; i++)
            ans += i < half ? -(long) nums[i] : nums[i];
        return ans;
    }
}
