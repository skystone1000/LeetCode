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
    private int m, n;
    private boolean[][] seen;

    // explore one island; false if it leaks
    private boolean closed(int[][] grid, int r, int c) {
        // stepping off the grid is a leak
        if (r < 0 || c < 0 || r >= m || c >= n) return false;
        if (grid[r][c] == 1 || seen[r][c]) return true;
        seen[r][c] = true;
        // visit all four, even after a leak
        boolean down = closed(grid, r + 1, c), up = closed(grid, r - 1, c);
        boolean right = closed(grid, r, c + 1), left = closed(grid, r, c - 1);
        return down && up && right && left;
    }

    public int closedIsland(int[][] grid) {
        m = grid.length;
        n = grid[0].length;
        seen = new boolean[m][n];
        int count = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                // a new island: count it if sealed
                if (grid[r][c] == 0 && !seen[r][c] && closed(grid, r, c)) count++;
        return count;
    }
}

// --------------------------------------------------------------------------------
// Approach 2 of 2: Sink the Border, Then Count (optimal)
// Time: O(m * n) Space: O(m * n)
// --------------------------------------------------------------------------------
class Solution {
    private int m, n;

    // turn this land, and all land joined to it, into water
    private void sink(int[][] grid, int r, int c) {
        if (r < 0 || c < 0 || r >= m || c >= n || grid[r][c] != 0) return;
        grid[r][c] = 1;
        sink(grid, r + 1, c);
        sink(grid, r - 1, c);
        sink(grid, r, c + 1);
        sink(grid, r, c - 1);
    }

    public int closedIsland(int[][] grid) {
        m = grid.length;
        n = grid[0].length;
        // land on the edge can never be closed
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                if (r == 0 || c == 0 || r == m - 1 || c == n - 1) sink(grid, r, c);
        int count = 0;
        // every island left is closed
        for (int r = 1; r < m - 1; r++)
            for (int c = 1; c < n - 1; c++)
                if (grid[r][c] == 0) {
                    count++;
                    sink(grid, r, c);
                }
        return count;
    }
}
