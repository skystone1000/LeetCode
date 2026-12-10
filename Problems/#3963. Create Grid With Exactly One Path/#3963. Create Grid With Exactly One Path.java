// ================================================================
// 3963. Create Grid With Exactly One Path
// Difficulty: Easy
// Tags: Array, String, Matrix
// URL:
// https://leetcode.com/problems/create-grid-with-exactly-one-path/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ================================================================

// ----------------------------------------------------------------
// Approach 1 of 2: Staircase, Like the Examples
// Time: O(m * n) Space: O(m * n)
// ----------------------------------------------------------------
class Solution {
    public String[] createGrid(int m, int n) {
        char[][] g = new char[m][n];
        for (char[] row : g) Arrays.fill(row, '#');
        int r = 0, c = 0;
        boolean right = true;
        g[0][0] = '.';
        // alternate right and down
        while (r < m - 1 || c < n - 1) {
            // at an edge, the other move is forced
            if ((right && c < n - 1) || r == m - 1) c++;
            else r++;
            right = !right;
            g[r][c] = '.';
        }
        String[] out = new String[m];
        for (int i = 0; i < m; i++) out[i] = new String(g[i]);
        return out;
    }
}

// ----------------------------------------------------------------
// Approach 2 of 2: Top Row, Then Right Column (optimal)
// Time: O(m * n) Space: O(m * n)
// ----------------------------------------------------------------
class Solution {
    public String[] createGrid(int m, int n) {
        String[] g = new String[m];
        // the top row is fully free
        g[0] = ".".repeat(n);
        // other rows: walls, last cell free
        for (int r = 1; r < m; r++) g[r] = "#".repeat(n - 1) + ".";
        return g;
    }
}
