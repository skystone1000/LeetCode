// ===================================================
// 2256. Minimum Average Difference
// Difficulty: Medium
// Tags: Array, Prefix Sum
// URL:
// https://leetcode.com/problems/minimum-average-difference/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ===================================================

// ---------------------------------------------------
// Approach 1 of 2: Brute Force
// Time: O(n²) Space: O(1)
// ---------------------------------------------------
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        int best = 0;
        long long bestDiff = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            // add up the first i + 1 values
            long long left = 0;
            for (int k = 0; k <= i; k++) {
                left += nums[k];
            }
            // add up the rest
            long long right = 0;
            for (int k = i + 1; k < n; k++) {
                right += nums[k];
            }
            long long leftAvg = left / (i + 1);
            // an empty right side averages 0
            long long rightAvg = 0;
            if (i < n - 1) {
                rightAvg = right / (n - i - 1);
            }
            long long diff = leftAvg - rightAvg;
            if (diff < 0) {
                diff = -diff;
            }
            // strictly smaller keeps the first index
            if (diff < bestDiff) {
                bestDiff = diff;
                best = i;
            }
        }
        return best;
    }
};

// ---------------------------------------------------
// Approach 2 of 2: Running Prefix Sum (optimal)
// Time: O(n) Space: O(1)
// ---------------------------------------------------
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        // the sum of every value
        long long total = 0;
        for (int x : nums) {
            total += x;
        }
        int best = 0;
        long long bestDiff = LLONG_MAX;
        long long left = 0;
        for (int i = 0; i < n; i++) {
            // grow the left sum by one value
            left += nums[i];
            long long right = total - left;
            long long leftAvg = left / (i + 1);
            // an empty right side averages 0
            long long rightAvg = 0;
            if (i < n - 1) {
                rightAvg = right / (n - i - 1);
            }
            long long diff = leftAvg - rightAvg;
            if (diff < 0) {
                diff = -diff;
            }
            // strictly smaller keeps the first index
            if (diff < bestDiff) {
                bestDiff = diff;
                best = i;
            }
        }
        return best;
    }
};

// ---------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------
class Solution {
public:
  int minimumAverageDifference(vector<int>& v) {
    int n = v.size(), best = 0;
    long long total = 0, left = 0;
    for (int x : v) total += x;
    long long bestDiff = LLONG_MAX;
    for (int i = 0; i < n; i++) {
      // grow the left sum
      left += v[i];
      long long l = left / (i + 1), r = 0;
      if (i < n - 1) r = (total - left) / (n - i - 1);
      long long d = l > r ? l - r : r - l;
      // strictly smaller keeps the first index
      if (d < bestDiff) { bestDiff = d; best = i; }
    }
    return best;
  }
};
