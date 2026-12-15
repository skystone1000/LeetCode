// =======================================================================================
// 1992. Find All Groups of Farmland
// Difficulty: Medium
// Tags: Array, Depth-First Search, Breadth-First Search, Matrix
// URL: https://leetcode.com/problems/find-all-groups-of-farmland/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// =======================================================================================

// ---------------------------------------------------------------------------------------
// Approach 1 of 2: Flood Fill Each Group
// Time: O(m·n) Space: O(m·n)
// ---------------------------------------------------------------------------------------
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> groups;
        int dr[4] = {1, -1, 0, 0};
        int dc[4] = {0, 0, 1, -1};
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (land[r][c] != 1) continue;
                // the first cell we meet is the top-left corner
                int bottom = r, right = c;
                land[r][c] = 0;
                vector<pair<int, int>> stack = {{r, c}};
                // flood the whole group, marking each cell 0
                while (!stack.empty()) {
                    auto [x, y] = stack.back();
                    stack.pop_back();
                    bottom = max(bottom, x);
                    right = max(right, y);
                    for (int k = 0; k < 4; k++) {
                        int nx = x + dr[k], ny = y + dc[k];
                        if (nx >= 0 && nx < m && ny >= 0 && ny < n && land[nx][ny] == 1) {
                            land[nx][ny] = 0;
                            stack.push_back({nx, ny});
                        }
                    }
                }
                groups.push_back({r, c, bottom, right});
            }
        }
        return groups;
    }
};

// ---------------------------------------------------------------------------------------
// Approach 2 of 2: Walk From Each Top-Left Corner (optimal)
// Time: O(m·n) Space: O(1)
// ---------------------------------------------------------------------------------------
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> groups;
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (land[r][c] != 1) continue;
                // farmland above or to the left: not a corner
                if (r > 0 && land[r - 1][c] == 1) continue;
                if (c > 0 && land[r][c - 1] == 1) continue;
                // walk down, then right, to the far corner
                int bottom = r;
                while (bottom + 1 < m && land[bottom + 1][c] == 1) bottom++;
                int right = c;
                while (right + 1 < n && land[r][right + 1] == 1) right++;
                groups.push_back({r, c, bottom, right});
            }
        }
        return groups;
    }
};

// ---------------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------------------
class Solution {
public:
  vector<vector<int>> findFarmland(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<vector<int>> res;
    for (int r = 0; r < m; r++)
      for (int c = 0; c < n; c++) {
        // start only at a top-left corner
        if (!g[r][c] || (r && g[r-1][c]) || (c && g[r][c-1]))
          continue;
        int b = r, e = c;
        // walk down, then right
        while (b + 1 < m && g[b+1][c]) b++;
        while (e + 1 < n && g[r][e+1]) e++;
        res.push_back({r, c, b, e});
      }
    return res;
  }
};
