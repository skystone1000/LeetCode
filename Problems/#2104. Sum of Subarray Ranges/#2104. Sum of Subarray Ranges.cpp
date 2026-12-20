// =============================================================================
// 2104. Sum of Subarray Ranges
// Difficulty: Medium
// Tags: Array, Stack, Monotonic Stack
// URL: https://leetcode.com/problems/sum-of-subarray-ranges/
// 3 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// =============================================================================

// -----------------------------------------------------------------------------
// Approach 1 of 3: Check Every Subarray
// Time: O(n³) Space: O(1)
// -----------------------------------------------------------------------------
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        // every start and every end
        for (int start = 0; start < n; start++) {
            for (int end = start; end < n; end++) {
                // scan the subarray for its
                // extremes
                int big = nums[start];
                int small = nums[start];
                for (int k = start; k <= end; k++) {
                    big = max(big, nums[k]);
                    small = min(small, nums[k]);
                }
                total += (long long)big - small;
            }
        }
        return total;
    }
};

// -----------------------------------------------------------------------------
// Approach 2 of 3: Grow From Each Start
// Time: O(n²) Space: O(1)
// -----------------------------------------------------------------------------
class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        for (int start = 0; start < n; start++) {
            int big = nums[start];
            int small = nums[start];
            // grow the end one step at a time
            for (int end = start; end < n; end++) {
                // only the new number can change
                // them
                big = max(big, nums[end]);
                small = min(small, nums[end]);
                total += (long long)big - small;
            }
        }
        return total;
    }
};

// -----------------------------------------------------------------------------
// Approach 3 of 3: Monotonic Stack Counting (optimal)
// Time: O(n) Space: O(n)
// -----------------------------------------------------------------------------
class Solution {
public:
    long long sumOfMaximums(vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        // indexes whose values fall from bottom to top
        vector<int> stack;
        for (int i = 0; i <= n; i++) {
            // a bigger number, or the end, pops the top
            while (!stack.empty() && (i == n || nums[stack.back()] < nums[i])) {
                int mid = stack.back();
                stack.pop_back();
                int left = -1;
                if (!stack.empty()) {
                    left = stack.back();
                }
                // mid is the largest in this many subarrays
                long long count = (long long)(mid - left) * (i - mid);
                total += nums[mid] * count;
            }
            stack.push_back(i);
        }
        return total;
    }

    long long subArrayRanges(vector<int>& nums) {
        // the smallest is the largest once signs flip
        vector<int> flipped;
        for (int x : nums) {
            flipped.push_back(-x);
        }
        return sumOfMaximums(nums) + sumOfMaximums(flipped);
    }
};

// -----------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------------------------------
class Solution {
public:
  long long sumMax(vector<int>& a) {
    int n = a.size();
    long long sum = 0;
    vector<int> st;
    for (int i = 0; i <= n; i++) {
      while (!st.empty() && (i == n || a[st.back()] < a[i])) {
        int mid = st.back(); st.pop_back();
        int left = st.empty() ? -1 : st.back();
        sum += (long long)a[mid] * (mid - left) * (i - mid);
      }
      st.push_back(i);
    }
    return sum;
  }
  long long subArrayRanges(vector<int>& nums) {
    vector<int> neg;
    for (int x : nums) neg.push_back(-x);
    return sumMax(nums) + sumMax(neg);
  }
};
