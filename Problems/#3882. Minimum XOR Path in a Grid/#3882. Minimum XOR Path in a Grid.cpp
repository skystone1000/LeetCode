// ================================================================
// 3882. Minimum XOR Path in a Grid
// Difficulty: Medium
// Tags: Array, Dynamic Programming, Bit Manipulation, Matrix
// URL: https://leetcode.com/problems/minimum-xor-path-in-a-grid/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ================================================================

// ----------------------------------------------------------------
// Approach 1 of 2: Try Every Path
// Time: O(2^(m+n)) Space: O(m + n)
// ----------------------------------------------------------------
class Solution {
    int best = INT_MAX;
    // carry the XOR of the path so far
    void walk(vector<vector<int>>& g, int i, int j, int acc) {
        acc ^= g[i][j];
        int m = g.size(), n = g[0].size();
        // at the corner, one full path is done
        if (i == m - 1 && j == n - 1) {
            best = min(best, acc);
            return;
        }
        // branch: step down, then step right
        if (i + 1 < m) walk(g, i + 1, j, acc);
        if (j + 1 < n) walk(g, i, j + 1, acc);
    }
public:
    int minCost(vector<vector<int>>& grid) {
        walk(grid, 0, 0, 0);
        return best;
    }
};

// ----------------------------------------------------------------
// Approach 2 of 2: Reachable XOR Sets (optimal)
// Time: O(m * n * 1024) Space: O(n * 1024)
// ----------------------------------------------------------------
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int n = grid[0].size();
        // prev[j][x]: does XOR x reach the cell above?
        vector<vector<bool>> prev(n, vector<bool>(1024, false));
        // the path enters the start with XOR 0
        prev[0][0] = true;
        for (int i = 0; i < grid.size(); i++) {
            vector<vector<bool>> cur(n, vector<bool>(1024, false));
            for (int j = 0; j < n; j++) {
                for (int x = 0; x < 1024; x++) {
                    // from above or left, then XOR this cell
                    bool fromAbove = prev[j][x];
                    bool fromLeft = j > 0 && cur[j - 1][x];
                    if (fromAbove || fromLeft)
                        cur[j][x ^ grid[i][j]] = true;
                }
            }
            prev = cur;
        }
        // the smallest XOR that reaches the corner
        int x = 0;
        while (!prev[n - 1][x]) x++;
        return x;
    }
};

// ----------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------
class Solution {
public:
  int minCost(vector<vector<int>>& g) {
    int n = g[0].size();
    // prev[j][x]: XOR x reaches the cell above
    vector<vector<bool>> prev(n, vector<bool>(1024));
    // the path enters the start with XOR 0
    prev[0][0] = true;
    for (int i = 0; i < g.size(); i++) {
      vector<vector<bool>> cur(n, vector<bool>(1024));
      for (int j = 0; j < n; j++)
        for (int x = 0; x < 1024; x++)
          if (prev[j][x] || (j > 0 && cur[j - 1][x]))
            cur[j][x ^ g[i][j]] = true;
      prev = cur;
    }
    int x = 0;
    while (!prev[n - 1][x]) x++;
    return x;
  }
};
