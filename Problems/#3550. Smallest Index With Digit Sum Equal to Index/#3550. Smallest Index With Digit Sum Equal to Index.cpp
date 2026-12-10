class Solution {
public:
    int smallestIndex(vector<int>& nums) {
        // nums[i] <= 1000, so the digits of any value add to at most 27,
        // which 999 reaches. An index of 28 or more can never be matched,
        // so there is no point scanning past index 27.
        int limit = min((int)nums.size(), 28);
        for (int i = 0; i < limit; ++i) {
            int total = 0;
            // peel one digit at a time off the right
            for (int v = nums[i]; v > 0; v /= 10) total += v % 10;
            // scanning left to right, the first hit is already the smallest
            if (total == i) return i;
        }
        return -1;
    }
};
