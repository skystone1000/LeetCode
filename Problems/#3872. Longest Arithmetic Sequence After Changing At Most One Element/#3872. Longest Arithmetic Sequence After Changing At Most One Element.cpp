// =============================================================================================
// 3872. Longest Arithmetic Sequence After Changing At Most One Element
// Difficulty: Medium
// Tags: Array, Enumeration
// URL:
// https://leetcode.com/problems/longest-arithmetic-sequence-after-changing-at-most-one-element/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// =============================================================================================

// ---------------------------------------------------------------------------------------------
// Approach 1 of 2: Try Every Replacement
// Time: O(n^2) Space: O(1)
// ---------------------------------------------------------------------------------------------
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            int original = nums[i];
            // values worth trying at i
            vector<int> candidates = {original};
            // keep the step on the left going
            if (i >= 2) candidates.push_back(2 * nums[i - 1] - nums[i - 2]);
            // keep the step on the right going
            if (i + 2 < n) candidates.push_back(2 * nums[i + 1] - nums[i + 2]);
            // sit halfway between both neighbors
            if (i > 0 && i < n - 1) {
                int total = nums[i - 1] + nums[i + 1];
                if (total % 2 == 0) candidates.push_back(total / 2);
            }
            // rescan the whole array for each value
            for (int value : candidates) {
                nums[i] = value;
                best = max(best, longestRun(nums));
            }
            nums[i] = original;
        }
        return best;
    }

    // longest arithmetic subarray as it stands
    int longestRun(vector<int>& nums) {
        int best = 2;
        int length = 2;
        for (int j = 2; j < (int)nums.size(); j++) {
            // same step as before? the run grows
            if (nums[j] - nums[j - 1] == nums[j - 1] - nums[j - 2]) {
                length++;
            } else {
                length = 2;
            }
            best = max(best, length);
        }
        return best;
    }
};

// ---------------------------------------------------------------------------------------------
// Approach 2 of 2: Left and Right Runs (optimal)
// Time: O(n) Space: O(n)
// ---------------------------------------------------------------------------------------------
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        // left[i]: longest run ending at i
        vector<int> left(n, 2);
        left[0] = 1;
        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }
        // right[i]: longest run starting at i
        vector<int> right(n, 2);
        right[n - 1] = 1;
        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }
        int best = 0;
        // try replacing each index i
        for (int i = 0; i < n; i++) {
            // nums[i] sticks to the run on its left
            if (i > 0) best = max(best, left[i - 1] + 1);
            // or to the run on its right
            if (i < n - 1) best = max(best, right[i + 1] + 1);
            // or sits halfway between its neighbors
            if (i > 0 && i < n - 1) {
                int gap = nums[i + 1] - nums[i - 1];
                if (gap % 2 == 0) {
                    int step = gap / 2;
                    // whole left run if its step matches
                    int leftLen = 1;
                    if (i >= 2 && nums[i - 1] - nums[i - 2] == step) leftLen = left[i - 1];
                    // whole right run if its step matches
                    int rightLen = 1;
                    if (i + 2 < n && nums[i + 2] - nums[i + 1] == step) rightLen = right[i + 1];
                    best = max(best, leftLen + 1 + rightLen);
                }
            }
        }
        return best;
    }
};

// ---------------------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------------------------
class Solution {
public:
  int longestArithmetic(vector<int>& a) {
    int n = a.size(), best = 0;
    // L: run ending at i, R: run starting at i
    vector<int> L(n, 2), R(n, 2);
    L[0] = 1; R[n - 1] = 1;
    for (int i = 2; i < n; i++)
      if (a[i] - a[i-1] == a[i-1] - a[i-2]) L[i] = L[i-1] + 1;
    for (int i = n - 3; i >= 0; i--)
      if (a[i+1] - a[i] == a[i+2] - a[i+1]) R[i] = R[i+1] + 1;
    for (int i = 0; i < n; i++) {
      // stick to the left run or the right run
      if (i > 0) best = max(best, L[i-1] + 1);
      if (i < n - 1) best = max(best, R[i+1] + 1);
      if (i == 0 || i == n - 1 || (a[i+1] - a[i-1]) % 2) continue;
      // sit halfway: join runs whose steps match
      int d = (a[i+1] - a[i-1]) / 2;
      int l = (i > 1 && a[i-1] - a[i-2] == d) ? L[i-1] : 1;
      int r = (i < n - 2 && a[i+2] - a[i+1] == d) ? R[i+1] : 1;
      best = max(best, l + 1 + r);
    }
    return best;
  }
};
