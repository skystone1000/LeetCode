// ================================================================================
// 1254. Number of Closed Islands
// Difficulty: Medium
// Tags: Array, Depth-First Search, Breadth-First Search, Union-Find, Matrix
// URL: https://leetcode.com/problems/number-of-closed-islands/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ================================================================================

// --------------------------------------------------------------------------------
// Approach 1 of 2: Explore Each Island
// Time: O(m * n) Space: O(m * n)
// --------------------------------------------------------------------------------
class Solution {
    int m, n;
    vector<vector<bool>> seen;
    // explore one island; false if it leaks
    bool closed(vector<vector<int>>& grid, int r, int c) {
        // stepping off the grid is a leak
        if (r < 0 || c < 0 || r >= m || c >= n) return false;
        if (grid[r][c] == 1 || seen[r][c]) return true;
        seen[r][c] = true;
        // visit all four, even after a leak
        bool down = closed(grid, r + 1, c), up = closed(grid, r - 1, c);
        bool right = closed(grid, r, c + 1), left = closed(grid, r, c - 1);
        return down && up && right && left;
    }
public:
    int closedIsland(vector<vector<int>>& grid) {
        m = grid.size(), n = grid[0].size();
        seen.assign(m, vector<bool>(n, false));
        int count = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                // a new island: count it if sealed
                if (grid[r][c] == 0 && !seen[r][c] && closed(grid, r, c)) count++;
        return count;
    }
};

// --------------------------------------------------------------------------------
// Approach 2 of 2: Sink the Border, Then Count (optimal)
// Time: O(m * n) Space: O(m * n)
// --------------------------------------------------------------------------------
class Solution {
    int m, n;
    // turn this land, and all land joined to it, into water
    void sink(vector<vector<int>>& grid, int r, int c) {
        if (r < 0 || c < 0 || r >= m || c >= n || grid[r][c] != 0) return;
        grid[r][c] = 1;
        sink(grid, r + 1, c); sink(grid, r - 1, c);
        sink(grid, r, c + 1); sink(grid, r, c - 1);
    }
public:
    int closedIsland(vector<vector<int>>& grid) {
        m = grid.size(), n = grid[0].size();
        // land on the edge can never be closed
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (r == 0 || c == 0 || r == m - 1 || c == n - 1) sink(grid, r, c);
        int count = 0;
        // every island left is closed
        for (int r = 1; r < m - 1; r++)
            for (int c = 1; c < n - 1; c++)
                if (grid[r][c] == 0) { count++; sink(grid, r, c); }
        return count;
    }
};

// --------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------------------------
class Solution {
  int m, n;
  // sink this land and all joined to it
  void sink(vector<vector<int>>& g, int r, int c) {
    if (r < 0 || c < 0 || r >= m || c >= n || g[r][c]) return;
    g[r][c] = 1;
    sink(g, r + 1, c); sink(g, r - 1, c);
    sink(g, r, c + 1); sink(g, r, c - 1);
  }
public:
  int closedIsland(vector<vector<int>>& g) {
    m = g.size(), n = g[0].size();
    // edge land can never be closed
    for (int r = 0; r < m; r++)
      for (int c = 0; c < n; c++)
        if (r == 0 || c == 0 || r == m - 1 || c == n - 1) sink(g, r, c);
    int count = 0;
    // every island left is closed
    for (int r = 1; r < m - 1; r++)
      for (int c = 1; c < n - 1; c++)
        if (!g[r][c]) { count++; sink(g, r, c); }
    return count;
  }
};
