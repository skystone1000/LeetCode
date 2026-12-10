// ================================================================
// 2089. Find Target Indices After Sorting Array
// Difficulty: Easy
// Tags: Array, Binary Search, Sorting
// URL:
// https://leetcode.com/problems/find-target-indices-after-sorting-array/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ================================================================

// ----------------------------------------------------------------
// Approach 1 of 3: Sort and Scan
// Time: O(n log n) Space: O(1)
// ----------------------------------------------------------------
class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        // sort first, as the statement says
        sort(nums.begin(), nums.end());
        vector<int> ans;
        // keep every index holding target
        for (int i = 0; i < nums.size(); ++i) {
            if (nums[i] == target) ans.push_back(i);
        }
        return ans;
    }
};

// ----------------------------------------------------------------
// Approach 2 of 3: Sort, Then Binary Search
// Time: O(n log n) Space: O(1)
// ----------------------------------------------------------------
class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        sort(nums.begin(), nums.end());
        // first target, then first value past it
        int lo = firstAtLeast(nums, target);
        int hi = firstAtLeast(nums, target + 1);
        vector<int> ans;
        // the block between them is the answer
        for (int i = lo; i < hi; ++i) ans.push_back(i);
        return ans;
    }

private:
    int firstAtLeast(vector<int>& nums, int x) {
        int lo = 0, hi = nums.size();
        // shrink until lo is the first fit
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (nums[mid] >= x) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    }
};

// ----------------------------------------------------------------
// Approach 3 of 3: Count, Don't Sort (optimal)
// Time: O(n) Space: O(1)
// ----------------------------------------------------------------
class Solution {
public:
    vector<int> targetIndices(vector<int>& nums, int target) {
        int less = 0, equal = 0;
        // one pass, no sort
        for (int x : nums) {
            if (x < target) ++less;
            else if (x == target) ++equal;
        }
        vector<int> ans;
        // targets sit right after the smaller ones
        for (int i = less; i < less + equal; ++i) ans.push_back(i);
        return ans;
    }
};

// ----------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------
class Solution {
public:
  vector<int> targetIndices(vector<int>& nums, int target) {
    int less = 0, equal = 0;
    // count, never sort
    for (int x : nums) {
      if (x < target) ++less;
      else if (x == target) ++equal;
    }
    // targets start right after the smaller ones
    vector<int> ans;
    for (int i = less; i < less + equal; ++i) ans.push_back(i);
    return ans;
  }
};
