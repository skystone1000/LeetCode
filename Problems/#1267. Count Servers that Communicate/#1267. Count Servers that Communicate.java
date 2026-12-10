// ===========================================================================
// 1267. Count Servers that Communicate
// Difficulty: Medium
// Tags: Array, Depth-First Search, Breadth-First Search, Union-Find, Matrix,
// Counting
// URL: https://leetcode.com/problems/count-servers-that-communicate/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 2: Check Each Server's Row and Column
// Time: O(m * n * (m + n)) Space: O(1)
// ---------------------------------------------------------------------------
class Solution {
    public int countServers(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        int count = 0;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) continue;
                boolean found = false;
                // another server in this row?
                for (int k = 0; k < n; k++) {
                    if (k != c && grid[r][k] == 1) found = true;
                }
                // or in this column?
                for (int k = 0; k < m; k++) {
                    if (k != r && grid[k][c] == 1) found = true;
                }
                if (found) count++;
            }
        }
        return count;
    }
}

// ---------------------------------------------------------------------------
// Approach 2 of 2: Count Each Row and Column (optimal)
// Time: O(m * n) Space: O(m + n)
// ---------------------------------------------------------------------------
class Solution {
    public int countServers(int[][] grid) {
        int m = grid.length, n = grid[0].length;
        int[] rowCount = new int[m];
        int[] colCount = new int[n];
        // first pass: servers per row and column
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1) {
                    rowCount[r]++;
                    colCount[c]++;
                }
            }
        }
        int count = 0;
        // second pass: keep servers that are not alone
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 1 && (rowCount[r] > 1 || colCount[c] > 1)) {
                    count++;
                }
            }
        }
        return count;
    }
}
