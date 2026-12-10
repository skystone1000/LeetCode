// ===============================================================
// 462. Minimum Moves to Equal Array Elements II
// Difficulty: Medium
// Tags: Array, Math, Sorting
// URL:
// https://leetcode.com/problems/minimum-moves-to-equal-array-elements-ii/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===============================================================

// ---------------------------------------------------------------
// Approach 1 of 3: Try Every Target
// Time: O(n²) Space: O(1)
// ---------------------------------------------------------------
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        long long best = LLONG_MAX;
        // try every value as the target
        for (int target : nums) {
            // a bad target can pass 32 bits
            long long cost = 0;
            for (int x : nums) {
                cost += abs((long long)x - target);
            }
            best = min(best, cost);
        }
        return (int)best;
    }
};

// ---------------------------------------------------------------
// Approach 2 of 3: Sort, Then Take the Median
// Time: O(n log n) Space: O(1)
// ---------------------------------------------------------------
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        // the middle value is the target
        int median = nums[nums.size() / 2];
        // every value walks to it
        int moves = 0;
        for (int x : nums) {
            moves += abs(x - median);
        }
        return moves;
    }
};

// ---------------------------------------------------------------
// Approach 3 of 3: Quickselect the Median (optimal)
// Time: O(n) average Space: O(1)
// ---------------------------------------------------------------
class Solution {
public:
    int minMoves2(vector<int>& nums) {
        int mid = nums.size() / 2;
        // quickselect: the median lands at mid
        nth_element(nums.begin(), nums.begin() + mid, nums.end());
        int median = nums[mid];
        // every value walks to it
        int moves = 0;
        for (int x : nums) {
            moves += abs(x - median);
        }
        return moves;
    }
};

// ---------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------
class Solution {
public:
  int minMoves2(vector<int>& nums) {
    int mid = nums.size() / 2;
    // quickselect the median
    nth_element(nums.begin(),
      nums.begin() + mid, nums.end());
    int median = nums[mid];
    // every value walks to it
    int moves = 0;
    for (int x : nums) {
      moves += abs(x - median);
    }
    return moves;
  }
};
