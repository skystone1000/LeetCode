// ==========================================
// 3732. Maximum Product of Three Elements
// After One Replacement
// Difficulty: Medium
// Tags: Array, Math, Greedy, Sorting
// URL:
// https://leetcode.com/problems/maximum-product-of-three-elements-after-one-replacement/
// 2 approaches, brute force -> optimal. Each
// block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ==========================================

// ------------------------------------------
// Approach 1 of 2: Try Every Pair
// Time: O(n^2) Space: O(1)
// ------------------------------------------
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        long long best = 0;
        // try every pair of kept values
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                long long a = nums[i];
                long long p = a * nums[j];
                // only the size matters
                if (p < 0) {
                    p = -p;
                }
                best = max(best, p);
            }
        }
        // the third becomes 10^5 or -10^5
        return best * 100000;
    }
};

// ------------------------------------------
// Approach 2 of 2: Two Largest Sizes
// (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        // the two largest sizes so far
        long long first = 0;
        long long second = 0;
        for (int x : nums) {
            long long size = abs(x);
            if (size > first) {
                // old top moves down
                second = first;
                first = size;
            } else if (size > second) {
                second = size;
            }
        }
        // replaced value fixes sign
        return first * second * 100000;
    }
};

// ------------------------------------------
// Compact: the version shown in the
// 60-second Short
// ------------------------------------------
class Solution {
public:
  long long maxProduct(vector<int>& nums) {
    long long a = 0, b = 0;
    for (int x : nums) {
      long long s = abs(x);
      // a new largest pushes a down
      if (s > a) { b = a; a = s; }
      else if (s > b) b = s;
    }
    // replaced value fixes sign
    return a * b * 100000;
  }
};
