// =====================================================
// 3963. Create Grid With Exactly One Path
// Difficulty: Easy
// Tags: Array, String, Matrix
// URL:
// https://leetcode.com/problems/create-grid-with-exactly-one-path/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of them
// into LeetCode.
// =====================================================

// -----------------------------------------------------
// Approach 1 of 2: Staircase, Like the Examples
// Time: O(m * n) Space: O(m * n)
// -----------------------------------------------------
class Solution {
public:
    vector<string> createGrid(int m, int n) {
        vector<string> g(m, string(n, '#'));
        int r = 0, c = 0;
        bool right = true;
        g[0][0] = '.';
        // alternate right and down
        while (r < m - 1 || c < n - 1) {
            // at an edge, the other move is forced
            if ((right && c < n - 1) || r == m - 1) c++;
            else r++;
            right = !right;
            g[r][c] = '.';
        }
        return g;
    }
};

// -----------------------------------------------------
// Approach 2 of 2: Top Row, Then Right Column (optimal)
// Time: O(m * n) Space: O(m * n)
// -----------------------------------------------------
class Solution {
public:
    vector<string> createGrid(int m, int n) {
        // every row: walls, last cell free
        vector<string> g(m, string(n - 1, '#') + '.');
        // the top row is fully free
        g[0] = string(n, '.');
        return g;
    }
};

// -----------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------
class Solution {
public:
  vector<string> createGrid(int m, int n) {
    // every row: walls, last cell free
    vector<string> g(m, string(n - 1, '#') + '.');
    // the top row is fully free
    g[0] = string(n, '.');
    return g;
  }
};
