// ================================================
// 3736. Minimum Moves to Equal Array Elements III
// Difficulty: Easy
// Tags: Array, Math
// URL:
// https://leetcode.com/problems/minimum-moves-to-equal-array-elements-iii/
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
            // raise one smallest value
            nums[low]++;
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
        // the largest ends up last
        sort(nums.begin(), nums.end());
        int top = nums.back();
        int moves = 0;
        // each value costs its gap
        for (int x : nums) {
            moves += top - x;
        }
        return moves;
    }
};

// ------------------------------------------------
// Approach 3 of 3: Lift to the Largest (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int minMoves(vector<int>& nums) {
        // find the largest value
        int largest = nums[0];
        for (int x : nums) {
            if (x > largest) largest = x;
        }
        // raise each value to it
        int moves = 0;
        for (int x : nums) {
            moves += largest - x;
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
    // the largest is the target
    int largest = nums[0];
    for (int x : nums) {
      if (x > largest) largest = x;
    }
    // each value rises to it
    int moves = 0;
    for (int x : nums) {
      moves += largest - x;
    }
    return moves;
  }
};
