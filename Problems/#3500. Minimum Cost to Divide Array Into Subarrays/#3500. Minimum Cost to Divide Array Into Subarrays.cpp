// =====================================================================================
// 3500. Minimum Cost to Divide Array Into Subarrays
// Difficulty: Hard
// Tags: Array, Dynamic Programming, Prefix Sum, Li Chao Tree
// URL: https://leetcode.com/problems/minimum-cost-to-divide-array-into-subarrays/
// 4 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// =====================================================================================

// -------------------------------------------------------------------------------------
// Approach 1 of 4: Try Every First Cut
// Time: O(2^n) Space: O(n)
// -------------------------------------------------------------------------------------
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();
        K = k;
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        preNum.assign(n + 1, 0);
        preCost.assign(n + 1, 0);
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        return solve(0);
    }

private:
    int n;
    long long K;
    vector<long long> preNum;
    vector<long long> preCost;

    // cheapest way to cut nums[i..n-1] into pieces
    long long solve(int i) {
        // nothing left to cut
        if (i == n) {
            return 0;
        }
        long long best = LLONG_MAX;
        // try every end j for the piece that starts at i
        for (int j = i; j < n; j++) {
            long long piece = preNum[j + 1] * (preCost[j + 1] - preCost[i]);
            best = min(best, piece + solve(j + 1));
        }
        // k times every cost from i to the end
        return K * (preCost[n] - preCost[i]) + best;
    }
};

// -------------------------------------------------------------------------------------
// Approach 2 of 4: Remember Each Start
// Time: O(n^2) Space: O(n)
// -------------------------------------------------------------------------------------
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        n = nums.size();
        K = k;
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        preNum.assign(n + 1, 0);
        preCost.assign(n + 1, 0);
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        // memo[i] is -1 until solve(i) is known
        memo.assign(n + 1, -1);
        return solve(0);
    }

private:
    int n;
    long long K;
    vector<long long> preNum;
    vector<long long> preCost;
    vector<long long> memo;

    // cheapest way to cut nums[i..n-1] into pieces
    long long solve(int i) {
        // nothing left to cut
        if (i == n) {
            return 0;
        }
        // solved already? return the stored answer
        if (memo[i] != -1) {
            return memo[i];
        }
        long long best = LLONG_MAX;
        // try every end j for the piece that starts at i
        for (int j = i; j < n; j++) {
            long long piece = preNum[j + 1] * (preCost[j + 1] - preCost[i]);
            best = min(best, piece + solve(j + 1));
        }
        // k times every cost from i to the end
        // store the answer before returning it
        memo[i] = K * (preCost[n] - preCost[i]) + best;
        return memo[i];
    }
};

// -------------------------------------------------------------------------------------
// Approach 3 of 4: Fill the Table
// Time: O(n^2) Space: O(n)
// -------------------------------------------------------------------------------------
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        vector<long long> preNum(n + 1, 0);
        vector<long long> preCost(n + 1, 0);
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        // dp[i]: cheapest way to cut nums[i..n-1]
        vector<long long> dp(n + 1, 0);
        // dp[i] reads dp[j + 1], so fill right to left
        for (int i = n - 1; i >= 0; i--) {
            long long best = LLONG_MAX;
            // try every end j for the piece that starts at i
            for (int j = i; j < n; j++) {
                long long piece = preNum[j + 1] * (preCost[j + 1] - preCost[i]);
                best = min(best, piece + dp[j + 1]);
            }
            // k times every cost from i to the end
            dp[i] = (long long)k * (preCost[n] - preCost[i]) + best;
        }
        return dp[0];
    }
};

// -------------------------------------------------------------------------------------
// Approach 4 of 4: Keep the Lowest Lines (optimal)
// Time: O(n) Space: O(n)
// -------------------------------------------------------------------------------------
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        // preNum[i]: nums[0] + ... + nums[i - 1]
        // preCost[i]: cost[0] + ... + cost[i - 1]
        preNum.assign(n + 1, 0);
        vector<long long> preCost(n + 1, 0);
        for (int i = 0; i < n; i++) {
            preNum[i + 1] = preNum[i] + nums[i];
            preCost[i + 1] = preCost[i] + cost[i];
        }
        // dp[i]: cheapest way to cut nums[i..n-1]
        vector<long long> dp(n + 1, 0);
        // line m: y = a[m] - preNum[m] * x
        a.assign(n + 1, 0);
        a[n] = preNum[n] * preCost[n];
        // the lines that can still be the lowest
        deque<int> hull;
        hull.push_back(n);
        for (int i = n - 1; i >= 0; i--) {
            long long x = preCost[i];
            // the front line lost to the next: drop it
            while (hull.size() >= 2 && lineAt(hull[0], x) >= lineAt(hull[1], x)) {
                hull.pop_front();
            }
            // the front line is now the lowest at x
            dp[i] = (long long)k * (preCost[n] - preCost[i]) + lineAt(hull[0], x);
            // add the line for a piece that ends just before i
            a[i] = dp[i] + preNum[i] * preCost[i];
            while (hull.size() >= 2 && useless(hull[hull.size() - 2], hull.back(), i)) {
                hull.pop_back();
            }
            hull.push_back(i);
        }
        return dp[0];
    }

private:
    vector<long long> preNum;
    vector<long long> a;

    // the height of line m at x
    long long lineAt(int m, long long x) {
        return a[m] - preNum[m] * x;
    }

    // is line m2 never the lowest, between m1 and m3?
    bool useless(int m1, int m2, int m3) {
        long long left = (a[m1] - a[m3]) * (preNum[m1] - preNum[m2]);
        long long right = (a[m1] - a[m2]) * (preNum[m1] - preNum[m3]);
        return left >= right;
    }
};

// -------------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -------------------------------------------------------------------------------------
class Solution {
public:
  long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
    int n = nums.size();
    vector<long long> p(n + 1), c(n + 1), dp(n + 1), a(n + 1);
    for (int i = 0; i < n; i++) {
      p[i + 1] = p[i] + nums[i];
      c[i + 1] = c[i] + cost[i];
    }
    // line m: y = a[m] - p[m] * x; h keeps the lowest lines
    auto y = [&](int m, long long x) { return a[m] - p[m] * x; };
    auto bad = [&](int u, int v, int w) {
      return (a[u] - a[w]) * (p[u] - p[v]) >= (a[u] - a[v]) * (p[u] - p[w]);
    };
    a[n] = p[n] * c[n];
    deque<int> h{n};
    for (int i = n - 1; i >= 0; i--) {
      while (h.size() > 1 && y(h[0], c[i]) >= y(h[1], c[i])) h.pop_front();
      dp[i] = k * (c[n] - c[i]) + y(h[0], c[i]);
      a[i] = dp[i] + p[i] * c[i];
      while (h.size() > 1 && bad(h[h.size() - 2], h.back(), i)) h.pop_back();
      h.push_back(i);
    }
    return dp[0];
  }
};
