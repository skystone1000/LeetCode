// ==================================================================================
// 3619. Count Islands With Total Value Divisible by K
// Difficulty: Medium
// Tags: Array, Depth-First Search, Breadth-First Search, Union-Find, Matrix
// URL: https://leetcode.com/problems/count-islands-with-total-value-divisible-by-k/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==================================================================================

// ----------------------------------------------------------------------------------
// Approach 1 of 2: Union-Find, Then Sum Each Root
// Time: O(m * n · log(m * n)) Space: O(m * n)
// ----------------------------------------------------------------------------------
class Solution {
    vector<int> parent;
    // follow parents up to the root
    int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }
public:
    int countIslands(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        parent.resize(m * n);
        iota(parent.begin(), parent.end(), 0);
        // join each land cell to land on its right and below
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) continue;
                int id = r * n + c;
                if (c + 1 < n && grid[r][c + 1] > 0) parent[find(id)] = find(id + 1);
                if (r + 1 < m && grid[r + 1][c] > 0) parent[find(id)] = find(id + n);
            }
        // add every cell's value to its root
        vector<long long> total(m * n, 0);
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) total[find(r * n + c)] += grid[r][c];
        int count = 0;
        // one root per island: test its total
        for (int id = 0; id < m * n; id++)
            if (find(id) == id && total[id] > 0 && total[id] % k == 0) count++;
        return count;
    }
};

// ----------------------------------------------------------------------------------
// Approach 2 of 2: Flood Fill and Sum Each Island (optimal)
// Time: O(m * n) Space: O(m * n)
// ----------------------------------------------------------------------------------
class Solution {
    int m, n;
    // sum this island, sinking each cell as it is added
    long long sink(vector<vector<int>>& grid, int r, int c) {
        if (r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == 0) return 0;
        long long sum = grid[r][c];
        grid[r][c] = 0;
        sum += sink(grid, r + 1, c) + sink(grid, r - 1, c);
        sum += sink(grid, r, c + 1) + sink(grid, r, c - 1);
        return sum;
    }
public:
    int countIslands(vector<vector<int>>& grid, int k) {
        m = grid.size(), n = grid[0].size();
        int count = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                // new land starts an island: test its total
                if (grid[r][c] > 0 && sink(grid, r, c) % k == 0) count++;
        return count;
    }
};

// ----------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------------------
class Solution {
  int m, n;
  // sum this island, sinking each cell
  long long sink(vector<vector<int>>& g, int r, int c) {
    if (r < 0 || c < 0 || r >= m || c >= n || !g[r][c]) return 0;
    long long sum = g[r][c];
    g[r][c] = 0;
    sum += sink(g, r + 1, c) + sink(g, r - 1, c);
    sum += sink(g, r, c + 1) + sink(g, r, c - 1);
    return sum;
  }
public:
  int countIslands(vector<vector<int>>& g, int k) {
    m = g.size(), n = g[0].size();
    int count = 0;
    for (int r = 0; r < m; r++)
      for (int c = 0; c < n; c++)
        // new land: test its island's total
        if (g[r][c] && sink(g, r, c) % k == 0) count++;
    return count;
  }
};
