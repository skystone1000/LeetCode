// ===========================================================================
// 3665. Twisted Mirror Path Count
// Difficulty: Medium
// Tags: Array, Dynamic Programming, Matrix
// URL: https://leetcode.com/problems/twisted-mirror-path-count/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 2: Simulate Every Path
// Time: O(2^(m+n)) Space: O(m + n)
// ---------------------------------------------------------------------------
class Solution {
    static final int MOD = 1000000007;
    int[][] grid;
    int m, n;

    // follow one move, bouncing off any mirrors
    long follow(int i, int j, boolean movingRight) {
        while (i < m && j < n && grid[i][j] == 1) {
            // right turns down, down turns right
            if (movingRight) i++;
            else j++;
            movingRight = !movingRight;
        }
        // bounced off the grid: not a valid path
        if (i >= m || j >= n) return 0;
        return walk(i, j);
    }

    // count the paths from (i, j) to the corner
    long walk(int i, int j) {
        if (i == m - 1 && j == n - 1) return 1;
        long right = follow(i, j + 1, true);
        long down = follow(i + 1, j, false);
        return (right + down) % MOD;
    }

    public int uniquePaths(int[][] grid) {
        this.grid = grid;
        m = grid.length;
        n = grid[0].length;
        return (int) walk(0, 0);
    }
}

// ---------------------------------------------------------------------------
// Approach 2 of 2: Two Counts per Cell (optimal)
// Time: O(m * n) Space: O(m * n)
// ---------------------------------------------------------------------------
class Solution {
    public int uniquePaths(int[][] grid) {
        final int MOD = 1000000007;
        int m = grid.length, n = grid[0].length;
        // fromLeft[i][j]: ways to reach (i, j) moving right
        long[][] fromLeft = new long[m][n];
        // fromTop[i][j]: ways to reach (i, j) moving down
        long[][] fromTop = new long[m][n];
        // the robot starts at (0, 0)
        fromLeft[0][0] = 1;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (j > 0) {
                    // down-moves into the left cell go on right
                    fromLeft[i][j] = fromTop[i][j - 1];
                    // its right-moves go on only if it has no mirror
                    if (grid[i][j - 1] == 0)
                        fromLeft[i][j] += fromLeft[i][j - 1];
                    fromLeft[i][j] %= MOD;
                }
                if (i > 0) {
                    // right-moves into the cell above go on down
                    fromTop[i][j] = fromLeft[i - 1][j];
                    // its down-moves go on only if it has no mirror
                    if (grid[i - 1][j] == 0)
                        fromTop[i][j] += fromTop[i - 1][j];
                    fromTop[i][j] %= MOD;
                }
            }
        }
        return (int) ((fromLeft[m - 1][n - 1] + fromTop[m - 1][n - 1]) % MOD);
    }
}
