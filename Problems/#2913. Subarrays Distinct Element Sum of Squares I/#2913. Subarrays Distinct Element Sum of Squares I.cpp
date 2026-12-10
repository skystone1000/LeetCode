// =============================================================================
// 2913. Subarrays Distinct Element Sum of Squares I
// Difficulty: Easy
// Tags: Array, Hash Table, Binary Indexed Tree, Segment Tree
// URL:
// https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-i/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// =============================================================================

// -----------------------------------------------------------------------------
// Approach 1 of 2: Rebuild a Set per Subarray
// Time: O(n³) Space: O(n)
// -----------------------------------------------------------------------------
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size(), total = 0;
        // every start i, then every end j
        for (int i = 0; i < n; ++i) {
            for (int j = i; j < n; ++j) {
                // rebuild the set of nums[i..j]
                unordered_set<int> seen(nums.begin() + i, nums.begin() + j + 1);
                int d = seen.size();
                total += d * d;
            }
        }
        return total;
    }
};

// -----------------------------------------------------------------------------
// Approach 2 of 2: Grow the Window From Each Start (optimal)
// Time: O(n²) Space: O(1)
// -----------------------------------------------------------------------------
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size(), total = 0;
        for (int i = 0; i < n; ++i) {
            // values are 1..100: 101 flags
            vector<bool> seen(101, false);
            int distinct = 0;
            // grow the window right
            for (int j = i; j < n; ++j) {
                // a new value adds one
                if (!seen[nums[j]]) {
                    seen[nums[j]] = true;
                    ++distinct;
                }
                // nums[i..j] ends here
                total += distinct * distinct;
            }
        }
        return total;
    }
};

// -----------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------------------------------
class Solution {
public:
  int sumCounts(vector<int>& nums) {
    int n = nums.size(), s = 0;
    for (int i = 0; i < n; ++i) {
      // values are 1..100: flags are the set
      vector<bool> seen(101);
      int d = 0;
      // stretch the end to the right
      for (int j = i; j < n; ++j) {
        if (!seen[nums[j]]) { seen[nums[j]] = true; ++d; }
        s += d * d;
      }
    }
    return s;
  }
};
