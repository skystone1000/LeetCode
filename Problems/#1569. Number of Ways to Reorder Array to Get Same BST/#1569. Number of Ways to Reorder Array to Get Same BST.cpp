// ==============================================================
// 1569. Number of Ways to Reorder Array to Get Same BST
// Difficulty: Hard
// Tags: Binary Search Tree, Combinatorics, Divide and Conquer,
// Dynamic Programming, Math, Array, Tree, Binary Tree,
// Memoization, Union-Find, Fermat's Little Theorem
// URL:
// https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==============================================================

// --------------------------------------------------------------
// Approach 1 of 2: Try Every Order
// Time: O(n! · n²) Space: O(n)
// --------------------------------------------------------------
class Solution {
public:
    int numOfWays(vector<int>& nums) {
        vector<int> target = shape(nums);
        vector<int> p(nums);
        sort(p.begin(), p.end());
        long long count = 0;
        // try every order of the values
        do {
            if (shape(p) == target) ++count;
        } while (next_permutation(p.begin(), p.end()));
        // the original order is not a reorder
        return (count - 1) % 1000000007;
    }

private:
    // parent[v]: the node v hangs from
    vector<int> shape(const vector<int>& a) {
        int n = a.size();
        vector<int> parent(n + 1, 0), lc(n + 1, 0), rc(n + 1, 0);
        for (int i = 1; i < n; ++i) {
            int cur = a[0];
            // walk down to an empty slot
            while (true) {
                vector<int>& side = a[i] < cur ? lc : rc;
                if (side[cur] == 0) {
                    side[cur] = a[i];
                    parent[a[i]] = cur;
                    break;
                }
                cur = side[cur];
            }
        }
        return parent;
    }
};

// --------------------------------------------------------------
// Approach 2 of 2: Interleave the Two Halves (optimal)
// Time: O(n²) Space: O(n²)
// --------------------------------------------------------------
class Solution {
public:
    int numOfWays(vector<int>& nums) {
        int n = nums.size();
        // Pascal's triangle: C[i][j] is i choose j
        C.assign(n + 1, vector<long long>(n + 1, 0));
        for (int i = 0; i <= n; ++i) {
            C[i][0] = 1;
            for (int j = 1; j <= i; ++j)
                C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
        // every order counted, minus the original
        return (ways(nums) - 1 + MOD) % MOD;
    }

private:
    const long long MOD = 1000000007;
    vector<vector<long long>> C;

    long long ways(const vector<int>& a) {
        if (a.size() <= 2) return 1;
        // the root splits the rest in two
        vector<int> left, right;
        for (int i = 1; i < a.size(); ++i) {
            if (a[i] < a[0]) left.push_back(a[i]);
            else right.push_back(a[i]);
        }
        // pick the left half's seats, then order each half
        long long r = C[a.size() - 1][left.size()];
        r = r * ways(left) % MOD;
        return r * ways(right) % MOD;
    }
};

// --------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------
class Solution {
  long long M = 1e9 + 7;
  vector<vector<long long>> C;
  long long ways(vector<int>& a) {
    if (a.size() < 3) return 1;
    vector<int> l, r;
    for (int x : a)
      if (x != a[0]) (x < a[0] ? l : r).push_back(x);
    long long w = C[a.size() - 1][l.size()];
    return w * ways(l) % M * ways(r) % M;
  }
public:
  int numOfWays(vector<int>& a) {
    C.assign(a.size() + 1, vector<long long>(a.size() + 1, 1));
    for (int i = 2; i < C.size(); ++i)
      for (int j = 1; j < i; ++j)
        C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % M;
    return (ways(a) - 1 + M) % M;
  }
};
