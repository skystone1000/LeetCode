// ========================================================================
// 3551. Minimum Swaps to Sort by Digit Sum
// Difficulty: Medium
// Tags: Array, Hash Table, Sorting
// URL: https://leetcode.com/problems/minimum-swaps-to-sort-by-digit-sum/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ========================================================================

// ------------------------------------------------------------------------
// Approach 1 of 2: Swap Each Slot Into Place
// Time: O(n²) Space: O(n)
// ------------------------------------------------------------------------
class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        auto digitSum = [](int x) {
            int s = 0;
            for (; x > 0; x /= 10) s += x % 10;
            return s;
        };
        // the order we are aiming for
        vector<int> want(nums);
        sort(want.begin(), want.end(), [&](int a, int b) {
            int sa = digitSum(a), sb = digitSum(b);
            return sa != sb ? sa < sb : a < b;
        });
        vector<int> cur(nums);
        int swaps = 0;
        for (int i = 0; i < n; ++i) {
            if (cur[i] == want[i]) continue;
            // search for the value that belongs here
            int j = i + 1;
            while (cur[j] != want[i]) ++j;
            swap(cur[i], cur[j]);
            ++swaps;
        }
        return swaps;
    }
};

// ------------------------------------------------------------------------
// Approach 2 of 2: Count the Cycles (optimal)
// Time: O(n log n) Space: O(n)
// ------------------------------------------------------------------------
class Solution {
public:
    int minSwaps(vector<int>& nums) {
        int n = nums.size();
        vector<int> sum(n, 0), order(n), target(n);
        for (int i = 0; i < n; ++i) {
            for (int x = nums[i]; x > 0; x /= 10) sum[i] += x % 10;
        }
        // indices, by digit sum, then by value
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int a, int b) {
            return make_pair(sum[a], nums[a]) < make_pair(sum[b], nums[b]);
        });
        // target[i]: where nums[i] must end up
        for (int k = 0; k < n; ++k) target[order[k]] = k;
        vector<bool> seen(n, false);
        int cycles = 0;
        for (int i = 0; i < n; ++i) {
            if (seen[i]) continue;
            // a new cycle: walk it once
            ++cycles;
            for (int j = i; !seen[j]; j = target[j]) seen[j] = true;
        }
        // a cycle of length k takes k - 1 swaps
        return n - cycles;
    }
};

// ------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------
class Solution {
public:
  int minSwaps(vector<int>& a) {
    int n = a.size(), c = 0;
    vector<int> s(n), o(n), t(n);
    for (int i = 0; i < n; ++i)
      for (int x = a[i]; x; x /= 10) s[i] += x % 10;
    iota(o.begin(), o.end(), 0);
    sort(o.begin(), o.end(), [&](int i, int j) {
      return pair(s[i], a[i]) < pair(s[j], a[j]); });
    for (int k = 0; k < n; ++k) t[o[k]] = k;
    vector<bool> seen(n);
    for (int i = 0; i < n; ++i) {
      // each unseen index opens a cycle
      if (!seen[i]) ++c;
      for (int j = i; !seen[j]; j = t[j]) seen[j] = true;
    }
    return n - c;
  }
};
