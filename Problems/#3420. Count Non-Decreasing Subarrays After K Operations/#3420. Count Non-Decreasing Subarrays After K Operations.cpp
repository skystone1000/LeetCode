// ==========================================================================
// 3420. Count Non-Decreasing Subarrays After K Operations
// Difficulty: Hard
// Tags: Array, Stack, Segment Tree, Queue, Sliding Window, Monotonic Stack,
// Monotonic Queue
// URL:
// https://leetcode.com/problems/count-non-decreasing-subarrays-after-k-operations/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==========================================================================

// --------------------------------------------------------------------------
// Approach 1 of 2: Grow From Every Left End
// Time: O(n²) Space: O(1)
// --------------------------------------------------------------------------
class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        long long count = 0;
        // try every left end
        for (int left = 0; left < n; left++) {
            long long cost = 0;
            int top = nums[left];
            // grow right while the cost fits
            for (int right = left; right < n; right++) {
                top = max(top, nums[right]);
                cost += top - nums[right];
                if (cost > k) {
                    break;
                }
                count++;
            }
        }
        return count;
    }
};

// --------------------------------------------------------------------------
// Approach 2 of 2: Sliding Window, Monotonic Queue (optimal)
// Time: O(n) Space: O(n)
// --------------------------------------------------------------------------
class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        long long count = 0;
        long long cost = 0;
        int right = n - 1;
        // indexes of the running maximums
        deque<int> leaders;
        for (int left = n - 1; left >= 0; left--) {
            // nums[left] takes over smaller leaders
            while (!leaders.empty() && nums[leaders.front()] <= nums[left]) {
                int j = leaders.front();
                leaders.pop_front();
                int end = right + 1;
                if (!leaders.empty()) {
                    end = leaders.front();
                }
                long long gap = nums[left] - nums[j];
                cost += gap * (end - j);
            }
            leaders.push_front(left);
            // too expensive: drop the right end
            while (cost > k) {
                cost -= nums[leaders.back()] - nums[right];
                if (leaders.back() == right) {
                    leaders.pop_back();
                }
                right--;
            }
            count += right - left + 1;
        }
        return count;
    }
};

// --------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------------------
class Solution {
public:
  long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
    long long count = 0, cost = 0;
    int right = nums.size() - 1;
    deque<int> leaders;
    for (int left = right; left >= 0; left--) {
      while (!leaders.empty() && nums[leaders.front()] <= nums[left]) {
        int j = leaders.front();
        leaders.pop_front();
        int end = right + 1;
        if (!leaders.empty()) end = leaders.front();
        long long gap = nums[left] - nums[j];
        cost += gap * (end - j);
      }
      leaders.push_front(left);
      while (cost > k) {
        cost -= nums[leaders.back()] - nums[right];
        if (leaders.back() == right) leaders.pop_back();
        right--;
      }
      count += right - left + 1;
    }
    return count;
  }
};
