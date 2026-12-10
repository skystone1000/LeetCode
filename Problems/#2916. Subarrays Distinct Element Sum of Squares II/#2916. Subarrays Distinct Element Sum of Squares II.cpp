// =====================================================================
// 2916. Subarrays Distinct Element Sum of Squares II
// Difficulty: Hard
// Tags: Array, Hash Table, Binary Indexed Tree, Segment Tree
// URL:
// https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-ii/
// 3 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =====================================================================

// ---------------------------------------------------------------------
// Approach 1 of 3: Grow From Each Start
// Time: O(n²) Space: O(n)
// ---------------------------------------------------------------------
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        long long total = 0;
        // every start i
        for (int i = 0; i < n; ++i) {
            unordered_set<int> seen;
            // grow the end j to the right
            for (int j = i; j < n; ++j) {
                seen.insert(nums[j]);
                long long d = seen.size();
                total = (total + d * d) % MOD;
            }
        }
        return total;
    }
};

// ---------------------------------------------------------------------
// Approach 2 of 3: Sweep the End, Bump Every Start
// Time: O(n²) Space: O(n)
// ---------------------------------------------------------------------
class Solution {
public:
    int sumCounts(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        // f[i] = distinct count of nums[i..j]
        vector<long long> f(n, 0);
        vector<int> last(100001, -1);
        long long sq = 0, ans = 0;
        for (int j = 0; j < n; ++j) {
            int p = last[nums[j]];
            last[nums[j]] = j;
            // starts after p gain nums[j]
            for (int i = p + 1; i <= j; ++i) {
                // (f+1)^2 - f^2 = 2f + 1
                sq += 2 * f[i] + 1;
                f[i]++;
            }
            // sq sums every start
            ans = (ans + sq) % MOD;
        }
        return ans;
    }
};

// ---------------------------------------------------------------------
// Approach 3 of 3: Sweep + Segment Tree (optimal)
// Time: O(n log n) Space: O(n)
// ---------------------------------------------------------------------
class Solution {
    // sum[x]: f over node x's range, minus
    // the bumps its ancestors still hold
    vector<long long> sum, tag;

    // add one to f[l..r]; return the old sum
    long long bump(int x, int a, int b, int l, int r, long long above) {
        if (r < a || b < l) return 0;
        long long k = min(b, r) - max(a, l) + 1, old;
        if (l <= a && b <= r) {
            // fully covered: tag it, stop here
            old = sum[x] + above * k;
            tag[x]++;
        } else {
            int m = (a + b) / 2;
            long long down = above + tag[x];
            old = bump(2 * x, a, m, l, r, down);
            old += bump(2 * x + 1, m + 1, b, l, r, down);
        }
        sum[x] += k;
        return old;
    }

public:
    int sumCounts(vector<int>& nums) {
        const long long MOD = 1e9 + 7;
        int n = nums.size();
        sum.assign(4 * n, 0);
        tag.assign(4 * n, 0);
        vector<int> last(100001, -1);
        long long sq = 0, ans = 0;
        for (int j = 0; j < n; ++j) {
            int p = last[nums[j]];
            last[nums[j]] = j;
            // starts p+1..j gain one: +2f+1 each
            long long old = bump(1, 0, n - 1, p + 1, j, 0);
            sq = (sq + 2 * old + j - p) % MOD;
            ans = (ans + sq) % MOD;
        }
        return ans;
    }
};

// ---------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------
class Solution {
  vector<long long> s, z;
  // +1 on f[l..r]; return the old sum
  long long go(int x, int a, int b, int l, int r, long long t) {
    if (r < a || b < l) return 0;
    long long o, k = min(b, r) - max(a, l) + 1, u = t + z[x];
    if (l <= a && b <= r) o = s[x] + t * k, z[x]++;
    else {
      int m = (a + b) / 2;
      o = go(2 * x, a, m, l, r, u) + go(2 * x + 1, m + 1, b, l, r, u);
    }
    s[x] += k;
    return o;
  }
public:
  int sumCounts(vector<int>& nums) {
    int n = nums.size(); s.assign(4 * n, 0); z.assign(4 * n, 0);
    vector<int> last(100001, -1);
    long long sq = 0, ans = 0, M = 1e9 + 7;
    for (int j = 0; j < n; ++j) {
      int p = last[nums[j]]; last[nums[j]] = j;
      // each f in (p, j] grows: +2f+1
      sq = (sq + 2 * go(1, 0, n - 1, p + 1, j, 0) + j - p) % M;
      ans = (ans + sq) % M;
    }
    return ans;
  }
};
