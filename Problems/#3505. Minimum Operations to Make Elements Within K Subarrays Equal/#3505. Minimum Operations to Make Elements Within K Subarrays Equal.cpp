// ==============================================================================
// 3505. Minimum Operations to Make Elements Within K Subarrays Equal
// Difficulty: Hard
// Tags: Array, Sliding Window, Heap (Priority Queue), Dynamic Programming, Hash
// Table, Math
// URL:
// https://leetcode.com/problems/minimum-operations-to-make-elements-within-k-subarrays-equal/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==============================================================================

// ------------------------------------------------------------------------------
// Approach 1 of 2: Sort Every Window
// Time: O(n · x log x + n · k) Space: O(n · k)
// ------------------------------------------------------------------------------
class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        // cost[s]: make the window at s equal
        vector<long long> cost(n - x + 1, 0);
        for (int s = 0; s + x <= n; s++) {
            vector<int> window(nums.begin() + s, nums.begin() + s + x);
            sort(window.begin(), window.end());
            int median = window[x / 2];
            for (int v : window) {
                cost[s] += abs(v - median);
            }
        }
        // dp[j][i]: j windows in the first i values
        const long long INF = LLONG_MAX / 2;
        vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, INF));
        for (int i = 0; i <= n; i++) {
            dp[0][i] = 0;
        }
        for (int j = 1; j <= k; j++) {
            for (int i = j * x; i <= n; i++) {
                // skip value i - 1
                long long skip = dp[j][i - 1];
                // or end a window there
                long long take = dp[j - 1][i - x] + cost[i - x];
                dp[j][i] = min(skip, take);
            }
        }
        return dp[k][n];
    }
};

// ------------------------------------------------------------------------------
// Approach 2 of 2: Two Sorted Halves, Then DP (optimal)
// Time: O(n log x + n · k) Space: O(n · k)
// ------------------------------------------------------------------------------
class Solution {
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        // low: the smaller half. high: the rest
        multiset<long long> low, high;
        long long lowSum = 0, highSum = 0;
        vector<long long> cost(n - x + 1, 0);
        for (int i = 0; i < n; i++) {
            // the new value joins a half
            long long v = nums[i];
            if (low.empty() || v <= *low.rbegin()) {
                low.insert(v);
                lowSum += v;
            } else {
                high.insert(v);
                highSum += v;
            }
            // the oldest value leaves
            if (i >= x) {
                long long old = nums[i - x];
                if (old <= *low.rbegin()) {
                    low.erase(low.find(old));
                    lowSum -= old;
                } else {
                    high.erase(high.find(old));
                    highSum -= old;
                }
            }
            // low keeps one extra, at most
            while (low.size() > high.size() + 1) {
                long long top = *low.rbegin();
                low.erase(low.find(top));
                lowSum -= top;
                high.insert(top);
                highSum += top;
            }
            while (low.size() < high.size()) {
                long long bottom = *high.begin();
                high.erase(high.begin());
                highSum -= bottom;
                low.insert(bottom);
                lowSum += bottom;
            }
            // a full window: price it
            if (i >= x - 1) {
                long long median = *low.rbegin();
                long long below = median * (long long)low.size() - lowSum;
                long long above = highSum - median * (long long)high.size();
                cost[i - x + 1] = below + above;
            }
        }
        // dp[j][i]: j windows in the first i values
        const long long INF = LLONG_MAX / 2;
        vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, INF));
        for (int i = 0; i <= n; i++) {
            dp[0][i] = 0;
        }
        for (int j = 1; j <= k; j++) {
            for (int i = j * x; i <= n; i++) {
                // skip value i - 1
                long long skip = dp[j][i - 1];
                // or end a window there
                long long take = dp[j - 1][i - x] + cost[i - x];
                dp[j][i] = min(skip, take);
            }
        }
        return dp[k][n];
    }
};

// ------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------------
class Solution {
public:
  long long minOperations(vector<int>& a, int x, int k) {
    int n = a.size();
    // two halves of the window, and their sums
    multiset<long long> lo, hi;
    long long sLo = 0, sHi = 0;
    vector<long long> cost(n - x + 1);
    for (int i = 0; i < n; i++) {
      // a[i] joins a half
      if (lo.empty() || a[i] <= *lo.rbegin()) {
        lo.insert(a[i]);
        sLo += a[i];
      } else {
        hi.insert(a[i]);
        sHi += a[i];
      }
      // a[i - x] leaves
      if (i >= x) {
        long long o = a[i - x];
        if (o <= *lo.rbegin()) {
          lo.erase(lo.find(o));
          sLo -= o;
        } else {
          hi.erase(hi.find(o));
          sHi -= o;
        }
      }
      // rebalance: the top of lo is the median
      while (lo.size() > hi.size() + 1) {
        long long t = *lo.rbegin();
        lo.erase(lo.find(t));
        sLo -= t;
        hi.insert(t);
        sHi += t;
      }
      while (lo.size() < hi.size()) {
        long long t = *hi.begin();
        hi.erase(hi.begin());
        sHi -= t;
        lo.insert(t);
        sLo += t;
      }
      // pull the window to its median
      if (i >= x - 1) {
        long long m = *lo.rbegin();
        long long below = m * (long long)lo.size() - sLo;
        long long above = sHi - m * (long long)hi.size();
        cost[i - x + 1] = below + above;
      }
    }
    // dp[j][i]: j windows in the first i values
    vector<vector<long long>> dp(k + 1, vector<long long>(n + 1, LLONG_MAX / 2));
    dp[0].assign(n + 1, 0);
    for (int j = 1; j <= k; j++) {
      for (int i = j * x; i <= n; i++) {
        // skip a[i - 1], or end a window there
        dp[j][i] = min(dp[j][i - 1], dp[j - 1][i - x] + cost[i - x]);
      }
    }
    return dp[k][n];
  }
};
