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
    public int[][] findFarmland(int[][] land) {
        int m = land.length, n = land[0].length;
        List<int[]> groups = new ArrayList<>();
        int[] dr = {1, -1, 0, 0};
        int[] dc = {0, 0, 1, -1};
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                if (land[r][c] != 1) continue;
                // the first cell we meet is the top-left corner
                int bottom = r, right = c;
                land[r][c] = 0;
                Deque<int[]> stack = new ArrayDeque<>();
                stack.push(new int[]{r, c});
                // flood the whole group, marking each cell 0
                while (!stack.isEmpty()) {
                    int[] cell = stack.pop();
                    bottom = Math.max(bottom, cell[0]);
                    right = Math.max(right, cell[1]);
                    for (int k = 0; k < 4; k++) {
                        int nx = cell[0] + dr[k], ny = cell[1] + dc[k];
                        if (nx >= 0 && nx < m && ny >= 0 && ny < n && land[nx][ny] == 1) {
                            land[nx][ny] = 0;
                            stack.push(new int[]{nx, ny});
                        }
                    }
                }
                groups.add(new int[]{r, c, bottom, right});
            }
        }
        return groups.toArray(new int[0][]);
    }
}

// ---------------------------------------------------------------------------------------
// Approach 2 of 2: Walk From Each Top-Left Corner (optimal)
// Time: O(m·n) Space: O(1)
// ---------------------------------------------------------------------------------------
class Solution {
    public int[][] findFarmland(int[][] land) {
        int m = land.length, n = land[0].length;
        List<int[]> groups = new ArrayList<>();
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
                groups.add(new int[]{r, c, bottom, right});
            }
        }
        return groups.toArray(new int[0][]);
    }
}
