// ===========================================================================
// 3942. Minimum Operations to Sort a Permutation
// Difficulty: Medium
// Tags: Array, Math, Breadth-First Search
// URL:
// https://leetcode.com/problems/minimum-operations-to-sort-a-permutation/
// 3 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 3: BFS Over Whole Arrays
// Time: O(n²) Space: O(n²)
// ---------------------------------------------------------------------------
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        vector<int> target(n);
        iota(target.begin(), target.end(), 0);
        // breadth-first over whole arrays
        map<vector<int>, int> dist = {{nums, 0}};
        queue<vector<int>> q;
        q.push(nums);
        while (!q.empty()) {
            vector<int> a = q.front();
            q.pop();
            if (a == target) return dist[a];
            // reverse it, or rotate it left by one
            vector<int> r(a.rbegin(), a.rend());
            vector<int> l = a;
            rotate(l.begin(), l.begin() + 1, l.end());
            for (const vector<int>& b : {r, l}) {
                if (!dist.count(b)) {
                    dist[b] = dist[a] + 1;
                    q.push(b);
                }
            }
        }
        // no reachable array is sorted
        return -1;
    }
};

// ---------------------------------------------------------------------------
// Approach 2 of 3: BFS Over Two-Number States
// Time: O(n) Space: O(n)
// ---------------------------------------------------------------------------
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        bool up = true, down = true;
        // climbs by one, or falls by one, wrapping
        for (int j = 0; j < n; j++) {
            int d = (nums[(j + 1) % n] - nums[j] + n) % n;
            if (d != 1 % n) up = false;
            if (d != n - 1) down = false;
        }
        // state: (flipped, left rotations)
        vector<vector<int>> dist(2, vector<int>(n, -1));
        dist[0][0] = 0;
        queue<pair<int, int>> q;
        q.push({0, 0});
        while (!q.empty()) {
            auto [f, s] = q.front();
            q.pop();
            int first = f ? nums[n - 1 - s] : nums[s];
            // sorted: it starts at 0 and climbs
            if (first == 0 && (f ? down : up)) return dist[f][s];
            // reverse, or rotate left by one
            pair<int, int> next[2] = {{1 - f, (n - s) % n}, {f, (s + 1) % n}};
            for (auto [g, t] : next) {
                if (dist[g][t] < 0) {
                    dist[g][t] = dist[f][s] + 1;
                    q.push({g, t});
                }
            }
        }
        return -1;
    }
};

// ---------------------------------------------------------------------------
// Approach 3 of 3: Count by Case (optimal)
// Time: O(n) Space: O(1)
// ---------------------------------------------------------------------------
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int i = find(nums.begin(), nums.end(), 0) - nums.begin();
        bool up = true, down = true;
        // climbs by one, or falls by one, wrapping
        for (int j = 0; j < n; j++) {
            int d = (nums[(j + 1) % n] - nums[j] + n) % n;
            if (d != 1 % n) up = false;
            if (d != n - 1) down = false;
        }
        int best = INT_MAX;
        // rotate i times, or reverse, rotate, reverse
        if (up) best = min(i, (n - i) % n + 2);
        // reverse then rotate, or rotate then reverse
        if (down) best = min({best, n - i, (i + 1) % n + 1});
        return best == INT_MAX ? -1 : best;
    }
};

// ---------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------
class Solution {
public:
  int minOperations(vector<int>& nums) {
    int n = nums.size();
    int i = find(nums.begin(), nums.end(), 0) - nums.begin();
    bool up = true, down = true;
    // climbs by one, or falls by one, wrapping
    for (int j = 0; j < n; j++) {
      int d = (nums[(j + 1) % n] - nums[j] + n) % n;
      if (d != 1 % n) up = false;
      if (d != n - 1) down = false;
    }
    int best = INT_MAX;
    // rotate i times, or reverse, rotate, reverse
    if (up) best = min(i, (n - i) % n + 2);
    // reverse then rotate, or rotate then reverse
    if (down) best = min({best, n - i, (i + 1) % n + 1});
    return best == INT_MAX ? -1 : best;
  }
};
