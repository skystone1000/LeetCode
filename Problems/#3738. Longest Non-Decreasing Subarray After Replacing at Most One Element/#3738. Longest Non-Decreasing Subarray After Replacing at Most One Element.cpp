// ======================================================================
// 3738. Longest Non-Decreasing Subarray After Replacing at Most One
// Element
// Difficulty: Medium
// Tags: Array, Dynamic Programming
// URL:
// https://leetcode.com/problems/longest-non-decreasing-subarray-after-replacing-at-most-one-element/
// 3 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ======================================================================

// ----------------------------------------------------------------------
// Approach 1 of 3: Recount Every Run
// Time: O(n^2) Space: O(n)
// ----------------------------------------------------------------------
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // run ending just before i
            int left = 0;
            if (i > 0) left = endLen(nums, i - 1);
            // run starting just after i
            int right = 0;
            if (i < n - 1) right = startLen(nums, i + 1);
            // nums[i] joins both runs if they fit together
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                best = max(best, left + 1 + right);
            } else {
                best = max(best, max(left, right) + 1);
            }
        }
        return best;
    }

    // longest non-decreasing run ending at i
    int endLen(vector<int>& nums, int i) {
        // first element, or a drop: the run is just nums[i]
        if (i == 0 || nums[i - 1] > nums[i]) return 1;
        return endLen(nums, i - 1) + 1;
    }

    // longest non-decreasing run starting at i
    int startLen(vector<int>& nums, int i) {
        // last element, or a drop: the run is just nums[i]
        if (i == (int)nums.size() - 1 || nums[i] > nums[i + 1]) return 1;
        return startLen(nums, i + 1) + 1;
    }
};

// ----------------------------------------------------------------------
// Approach 2 of 3: Remember Every Run
// Time: O(n) Space: O(n)
// ----------------------------------------------------------------------
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        // -1 means not solved yet
        vector<int> endMemo(n, -1);
        vector<int> startMemo(n, -1);
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // run ending just before i
            int left = 0;
            if (i > 0) left = endLen(nums, i - 1, endMemo);
            // run starting just after i
            int right = 0;
            if (i < n - 1) right = startLen(nums, i + 1, startMemo);
            // nums[i] joins both runs if they fit together
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                best = max(best, left + 1 + right);
            } else {
                best = max(best, max(left, right) + 1);
            }
        }
        return best;
    }

    // longest non-decreasing run ending at i
    int endLen(vector<int>& nums, int i, vector<int>& memo) {
        // solved already? return the stored answer
        if (memo[i] != -1) return memo[i];
        // first element, or a drop: the run is just nums[i]
        if (i == 0 || nums[i - 1] > nums[i]) {
            memo[i] = 1;
        } else {
            memo[i] = endLen(nums, i - 1, memo) + 1;
        }
        return memo[i];
    }

    // longest non-decreasing run starting at i
    int startLen(vector<int>& nums, int i, vector<int>& memo) {
        // solved already? return the stored answer
        if (memo[i] != -1) return memo[i];
        // last element, or a drop: the run is just nums[i]
        if (i == (int)nums.size() - 1 || nums[i] > nums[i + 1]) {
            memo[i] = 1;
        } else {
            memo[i] = startLen(nums, i + 1, memo) + 1;
        }
        return memo[i];
    }
};

// ----------------------------------------------------------------------
// Approach 3 of 3: Prefix and Suffix Arrays (optimal)
// Time: O(n) Space: O(n)
// ----------------------------------------------------------------------
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        // pref[i]: longest non-decreasing run ending at i
        vector<int> pref(n, 1);
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] <= nums[i]) pref[i] = pref[i - 1] + 1;
        }
        // suff[i]: longest non-decreasing run starting at i
        vector<int> suff(n, 1);
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] <= nums[i + 1]) suff[i] = suff[i + 1] + 1;
        }
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // run ending just before i
            int left = 0;
            if (i > 0) left = pref[i - 1];
            // run starting just after i
            int right = 0;
            if (i < n - 1) right = suff[i + 1];
            // nums[i] joins both runs if they fit together
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                best = max(best, left + 1 + right);
            } else {
                best = max(best, max(left, right) + 1);
            }
        }
        return best;
    }
};

// ----------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------
class Solution {
public:
  int longestSubarray(vector<int>& a) {
    int n = a.size(), best = 0;
    // pre[i]: run ending at i, suf[i]: run starting at i
    vector<int> pre(n, 1), suf(n, 1);
    for (int i = 1; i < n; i++)
      if (a[i - 1] <= a[i]) pre[i] = pre[i - 1] + 1;
    for (int i = n - 2; i >= 0; i--)
      if (a[i] <= a[i + 1]) suf[i] = suf[i + 1] + 1;
    // replace a[i]: join both runs, or extend one
    for (int i = 0; i < n; i++) {
      int l = i > 0 ? pre[i - 1] : 0;
      int r = i < n - 1 ? suf[i + 1] : 0;
      if (l && r && a[i - 1] <= a[i + 1]) best = max(best, l + 1 + r);
      else best = max(best, max(l, r) + 1);
    }
    return best;
  }
};
