// ==================================================================================
// 3105. Longest Strictly Increasing or Strictly Decreasing Subarray
// Difficulty: Easy
// Tags: Array
// URL:
// https://leetcode.com/problems/longest-strictly-increasing-or-strictly-decreasing-subarray/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==================================================================================

// ----------------------------------------------------------------------------------
// Approach 1 of 2: Grow From Every Start
// Time: O(n²) Space: O(1)
// ----------------------------------------------------------------------------------
class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        int n = nums.size();
        int best = 1;
        // try every starting index
        for (int start = 0; start < n; start++) {
            // grow a rising run from start
            int up = 1;
            while (start + up < n && nums[start + up] > nums[start + up - 1]) {
                up++;
            }
            // grow a falling run from start
            int down = 1;
            while (start + down < n && nums[start + down] < nums[start + down - 1]) {
                down++;
            }
            best = max(best, max(up, down));
        }
        return best;
    }
};

// ----------------------------------------------------------------------------------
// Approach 2 of 2: One Pass, Two Counters (optimal)
// Time: O(n) Space: O(1)
// ----------------------------------------------------------------------------------
class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        int n = nums.size();
        int best = 1;
        // run lengths ending at index i
        int up = 1;
        int down = 1;
        for (int i = 1; i < n; i++) {
            if (nums[i] > nums[i - 1]) {
                up++;
                down = 1;
            } else if (nums[i] < nums[i - 1]) {
                down++;
                up = 1;
            } else {
                // a tie breaks both runs
                up = 1;
                down = 1;
            }
            best = max(best, max(up, down));
        }
        return best;
    }
};

// ----------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------------------
class Solution {
public:
  int longestMonotonicSubarray(vector<int>& nums) {
    int best = 1;
    // run lengths ending at index i
    int up = 1;
    int down = 1;
    for (int i = 1; i < nums.size(); i++) {
      if (nums[i] > nums[i - 1]) {
        up++;
        down = 1;
      } else if (nums[i] < nums[i - 1]) {
        down++;
        up = 1;
      } else {
        up = 1;
        down = 1;
      }
      best = max(best, max(up, down));
    }
    return best;
  }
};
