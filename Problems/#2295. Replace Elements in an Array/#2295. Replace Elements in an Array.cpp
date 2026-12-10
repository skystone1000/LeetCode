// ==============================================================================
// 2295. Replace Elements in an Array
// Difficulty: Medium
// Tags: Array, Hash Table, Simulation
// URL: https://leetcode.com/problems/replace-elements-in-an-array/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==============================================================================

// ------------------------------------------------------------------------------
// Approach 1 of 2: Brute Force
// Time: O(n·m) Space: O(1)
// ------------------------------------------------------------------------------
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        int m = operations.size();
        for (int k = 0; k < m; k++) {
            int oldVal = operations[k][0];
            int newVal = operations[k][1];
            // scan for the old value
            for (int i = 0; i < n; i++) {
                if (nums[i] == oldVal) {
                    nums[i] = newVal;
                    // values are distinct, so stop
                    break;
                }
            }
        }
        return nums;
    }
};

// ------------------------------------------------------------------------------
// Approach 2 of 2: Value-to-Index Hash Map (optimal)
// Time: O(n + m) Space: O(n)
// ------------------------------------------------------------------------------
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        // where each value sits
        unordered_map<int, int> pos;
        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }
        int m = operations.size();
        for (int k = 0; k < m; k++) {
            int oldVal = operations[k][0];
            int newVal = operations[k][1];
            // jump straight to the old value
            int i = pos[oldVal];
            nums[i] = newVal;
            // the new value now lives there
            pos.erase(oldVal);
            pos[newVal] = i;
        }
        return nums;
    }
};

// ------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------------
class Solution {
public:
  vector<int> arrayChange(vector<int>& a, vector<vector<int>>& ops) {
    // where each value sits
    unordered_map<int, int> pos;
    for (int i = 0; i < a.size(); i++) pos[a[i]] = i;
    for (auto& op : ops) {
      // jump straight to the old value
      int i = pos[op[0]];
      a[i] = op[1];
      // the new value now lives there
      pos.erase(op[0]);
      pos[op[1]] = i;
    }
    return a;
  }
};
