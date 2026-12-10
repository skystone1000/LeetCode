// ================================================
// 1524. Number of Sub-arrays With Odd Sum
// Difficulty: Medium
// Tags: Array, Math, Dynamic Programming, Prefix
// Sum
// URL:
// https://leetcode.com/problems/number-of-sub-arrays-with-odd-sum/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ================================================

// ------------------------------------------------
// Approach 1 of 2: Check Every Subarray
// Time: O(n²) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1000000007;
        int n = arr.size();
        int count = 0;
        // every start
        for (int start = 0; start < n; start++) {
            int sum = 0;
            // grow it one number at a time
            for (int end = start; end < n; end++) {
                sum += arr[end];
                // an odd sum counts
                if (sum % 2 == 1) {
                    count = (count + 1) % MOD;
                }
            }
        }
        return count;
    }
};

// ------------------------------------------------
// Approach 2 of 2: Count Odd and Even Prefixes
// (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1000000007;
        // the empty prefix is even
        int even = 1;
        int odd = 0;
        int sum = 0;
        int count = 0;
        for (int i = 0; i < arr.size(); i++) {
            sum += arr[i];
            if (sum % 2 == 1) {
                // odd minus even is odd
                count = (count + even) % MOD;
                odd++;
            } else {
                // even minus odd is odd
                count = (count + odd) % MOD;
                even++;
            }
        }
        return count;
    }
};

// ------------------------------------------------
// Compact: the version shown in the 60-second
// Short
// ------------------------------------------------
class Solution {
public:
  int numOfSubarrays(vector<int>& arr) {
    const int MOD = 1000000007;
    // the empty prefix is even
    int even = 1, odd = 0, sum = 0, count = 0;
    for (int x : arr) {
      sum += x;
      // pair with the other parity
      if (sum % 2 == 1) {
        count = (count + even) % MOD;
        odd++;
      } else {
        count = (count + odd) % MOD;
        even++;
      }
    }
    return count;
  }
};
