// ================================================
// 453. Minimum Moves to Equal Array Elements
// Difficulty: Medium
// Tags: Array, Math
// URL:
// https://leetcode.com/problems/minimum-moves-to-equal-array-elements/
// 3 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ================================================

// ------------------------------------------------
// Approach 1 of 3: Simulate the Moves
// Time: O(n · k) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int minMoves(vector<int>& nums) {
        int moves = 0;
        while (true) {
            // find the smallest and the largest
            int low = 0, high = 0;
            for (int i = 1; i < nums.size(); i++) {
                if (nums[i] < nums[low]) low = i;
                if (nums[i] > nums[high]) high = i;
            }
            // all equal: nothing left to do
            if (nums[low] == nums[high]) break;
            // raise every value but one largest
            for (int i = 0; i < nums.size(); i++) {
                if (i != high) nums[i]++;
            }
            moves++;
        }
        return moves;
    }
};

// ------------------------------------------------
// Approach 2 of 3: Sort, Then Sum the Gaps
// Time: O(n log n) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int minMoves(vector<int>& nums) {
        // nums[0] becomes the smallest
        sort(nums.begin(), nums.end());
        int moves = 0;
        // each value costs its gap
        for (int i = 1; i < nums.size(); i++) {
            moves += nums[i] - nums[0];
        }
        return moves;
    }
};

// ------------------------------------------------
// Approach 3 of 3: Flip the Move (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int minMoves(vector<int>& nums) {
        // find the smallest value
        int smallest = nums[0];
        for (int x : nums) {
            if (x < smallest) smallest = x;
        }
        // lower each value to it
        int moves = 0;
        for (int x : nums) {
            moves += x - smallest;
        }
        return moves;
    }
};

// ------------------------------------------------
// Compact: the version shown in the 60-second
// Short
// ------------------------------------------------
class Solution {
public:
  int minMoves(vector<int>& nums) {
    // the smallest is the target
    int smallest = nums[0];
    for (int x : nums) {
      if (x < smallest) smallest = x;
    }
    // each value drops to it
    int moves = 0;
    for (int x : nums) {
      moves += x - smallest;
    }
    return moves;
  }
};
