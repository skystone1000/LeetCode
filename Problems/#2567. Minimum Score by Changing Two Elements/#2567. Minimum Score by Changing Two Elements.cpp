// ========================================================
// 2567. Minimum Score by Changing Two Elements
// Difficulty: Medium
// Tags: Array, Greedy, Sorting
// URL:
// https://leetcode.com/problems/minimum-score-by-changing-two-elements/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// ========================================================

// --------------------------------------------------------
// Approach 1 of 2: Try Every Pair
// Time: O(n³) Space: O(1)
// --------------------------------------------------------
class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        int n = nums.size();
        int best = INT_MAX;
        // try every pair of positions to change
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                // the range of the numbers we keep
                int smallest = INT_MAX;
                int largest = INT_MIN;
                for (int k = 0; k < n; k++) {
                    if (k != i && k != j) {
                        smallest = min(smallest, nums[k]);
                        largest = max(largest, nums[k]);
                    }
                }
                best = min(best, largest - smallest);
            }
        }
        return best;
    }
};

// --------------------------------------------------------
// Approach 2 of 2: Sort and Trim the Ends (optimal)
// Time: O(n log n) Space: O(1)
// --------------------------------------------------------
class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        // change the two smallest numbers
        int changeLow = nums[n - 1] - nums[2];
        // change the two largest numbers
        int changeHigh = nums[n - 3] - nums[0];
        // change the smallest and the largest
        int changeBoth = nums[n - 2] - nums[1];
        return min(changeLow, min(changeHigh, changeBoth));
    }
};

// --------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------
class Solution {
public:
  int minimizeSum(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    int n = nums.size();
    // change the two smallest
    int changeLow = nums[n - 1] - nums[2];
    // change the two largest
    int changeHigh = nums[n - 3] - nums[0];
    // change one at each end
    int changeBoth = nums[n - 2] - nums[1];
    return min(changeLow, min(changeHigh, changeBoth));
  }
};
