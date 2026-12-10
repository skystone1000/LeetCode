// =======================================================================
// 3934. Smallest Unique Subarray
// Difficulty: Hard
// Tags: Array, Hash Table, Binary Search, Rolling Hash, Suffix Array,
// Hash Function
// URL: https://leetcode.com/problems/smallest-unique-subarray/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =======================================================================

// -----------------------------------------------------------------------
// Approach 1 of 2: Count Every Length
// Time: O(n³) Space: O(n²)
// -----------------------------------------------------------------------
class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        // try every length, shortest first
        for (int len = 1; len <= n; len++) {
            map<vector<int>, int> count;
            // count every subarray of this length
            for (int i = 0; i + len <= n; i++) {
                vector<int> key(nums.begin() + i, nums.begin() + i + len);
                count[key]++;
            }
            // one seen exactly once is unique
            for (auto& entry : count) {
                if (entry.second == 1) {
                    return len;
                }
            }
        }
        return n;
    }
};

// -----------------------------------------------------------------------
// Approach 2 of 2: Binary Search on Length (optimal)
// Time: O(n log n) Space: O(n)
// -----------------------------------------------------------------------
class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int lo = 1;
        int hi = nums.size();
        while (lo < hi) {
            int mid = (lo + hi) / 2;
            if (hasUnique(nums, mid)) {
                // mid works, so try shorter
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return lo;
    }

    bool hasUnique(vector<int>& nums, int len) {
        long long base = 100007;
        long long mod = 10000000000037;
        // base to the power len
        long long power = 1;
        for (int k = 0; k < len; k++) {
            power = power * base % mod;
        }
        unordered_map<long long, int> count;
        long long h = 0;
        for (int i = 0; i < nums.size(); i++) {
            // add nums[i] on the right
            h = (h * base + nums[i]) % mod;
            if (i >= len) {
                // drop the number that left
                h = (h - nums[i - len] * power % mod + mod) % mod;
            }
            if (i >= len - 1) {
                count[h]++;
            }
        }
        // a hash seen once is a unique window
        for (auto& entry : count) {
            if (entry.second == 1) {
                return true;
            }
        }
        return false;
    }
};

// -----------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------------------------
class Solution {
public:
  int smallestUniqueSubarray(vector<int>& nums) {
    int lo = 1, hi = nums.size();
    while (lo < hi) {
      int mid = (lo + hi) / 2;
      // mid works, so try shorter
      if (unique(nums, mid)) hi = mid;
      else lo = mid + 1;
    }
    return lo;
  }
  bool unique(vector<int>& a, int L) {
    long long B = 100007, M = 10000000000037;
    long long P = 1, h = 0;
    for (int k = 0; k < L; k++) P = P * B % M;
    unordered_map<long long, int> cnt;
    for (int i = 0; i < a.size(); i++) {
      h = (h * B + a[i]) % M;
      // drop the number that left
      if (i >= L) h = (h - a[i - L] * P % M + M) % M;
      if (i >= L - 1) cnt[h]++;
    }
    for (auto& e : cnt) if (e.second == 1) return true;
    return false;
  }
};
