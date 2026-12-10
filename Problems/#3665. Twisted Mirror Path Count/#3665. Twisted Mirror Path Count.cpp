// ==============================================================================
// 3665. Twisted Mirror Path Count
// Difficulty: Medium
// Tags: Array, Dynamic Programming, Matrix
// URL: https://leetcode.com/problems/twisted-mirror-path-count/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==============================================================================

// ------------------------------------------------------------------------------
// Approach 1 of 2: Simulate Every Path
// Time: O(2^(m+n)) Space: O(m + n)
// ------------------------------------------------------------------------------
class Solution {
    const int MOD = 1000000007;

    // follow one move, bouncing off any mirrors
    long long follow(vector<vector<int>>& grid, int i, int j, bool movingRight) {
        int m = grid.size(), n = grid[0].size();
        while (i < m && j < n && grid[i][j] == 1) {
            // right turns down, down turns right
            if (movingRight) i++;
            else j++;
            movingRight = !movingRight;
        }
        // bounced off the grid: not a valid path
        if (i >= m || j >= n) return 0;
        return walk(grid, i, j);
    }

    // count the paths from (i, j) to the corner
    long long walk(vector<vector<int>>& grid, int i, int j) {
        int m = grid.size(), n = grid[0].size();
        if (i == m - 1 && j == n - 1) return 1;
        long long right = follow(grid, i, j + 1, true);
        long long down = follow(grid, i + 1, j, false);
        return (right + down) % MOD;
    }

public:
    int uniquePaths(vector<vector<int>>& grid) {
        return walk(grid, 0, 0);
    }
};

// ------------------------------------------------------------------------------
// Approach 2 of 2: Two Counts per Cell (optimal)
// Time: O(m * n) Space: O(m * n)
// ------------------------------------------------------------------------------
class Solution {
public:
    int uniquePaths(vector<vector<int>>& grid) {
        const int MOD = 1000000007;
        int m = grid.size(), n = grid[0].size();
        // fromLeft[i][j]: ways to reach (i, j) moving right
        vector<vector<long long>> fromLeft(m, vector<long long>(n, 0));
        // fromTop[i][j]: ways to reach (i, j) moving down
        vector<vector<long long>> fromTop(m, vector<long long>(n, 0));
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
        return (fromLeft[m - 1][n - 1] + fromTop[m - 1][n - 1]) % MOD;
    }
};

// ------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------------
class Solution {
public:
  int uniquePaths(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size(), M = 1e9 + 7;
    // L: arrived moving right, T: arrived moving down
    vector<vector<long long>> L(m, vector<long long>(n)), T = L;
    L[0][0] = 1;
    for (int i = 0; i < m; i++)
      for (int j = 0; j < n; j++) {
        // from the left: T always, L if no mirror
        if (j > 0) L[i][j] = T[i][j - 1];
        if (j > 0 && g[i][j - 1] == 0) L[i][j] += L[i][j - 1];
        // from the top: L always, T if no mirror
        if (i > 0) T[i][j] = L[i - 1][j];
        if (i > 0 && g[i - 1][j] == 0) T[i][j] += T[i - 1][j];
        L[i][j] %= M; T[i][j] %= M;
      }
    return (L[m - 1][n - 1] + T[m - 1][n - 1]) % M;
  }
};
