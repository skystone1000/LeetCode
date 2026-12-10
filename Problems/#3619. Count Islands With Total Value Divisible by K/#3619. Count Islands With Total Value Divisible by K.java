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
    private int[] parent;

    // follow parents up to the root
    private int find(int x) {
        while (parent[x] != x) x = parent[x] = parent[parent[x]];
        return x;
    }

    public int countIslands(int[][] grid, int k) {
        int m = grid.length, n = grid[0].length;
        parent = new int[m * n];
        for (int i = 0; i < m * n; i++) parent[i] = i;
        // join each land cell to land on its right and below
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 0) continue;
                int id = r * n + c;
                if (c + 1 < n && grid[r][c + 1] > 0) parent[find(id)] = find(id + 1);
                if (r + 1 < m && grid[r + 1][c] > 0) parent[find(id)] = find(id + n);
            }
        // add every cell's value to its root
        long[] total = new long[m * n];
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) total[find(r * n + c)] += grid[r][c];
        int count = 0;
        // one root per island: test its total
        for (int id = 0; id < m * n; id++)
            if (find(id) == id && total[id] > 0 && total[id] % k == 0) count++;
        return count;
    }
}

// ----------------------------------------------------------------------------------
// Approach 2 of 2: Flood Fill and Sum Each Island (optimal)
// Time: O(m * n) Space: O(m * n)
// ----------------------------------------------------------------------------------
class Solution {
    private int m, n;

    // sum this island, sinking each cell as it is added
    private long sink(int[][] grid, int r, int c) {
        long total = 0;
        Deque<int[]> stack = new ArrayDeque<>();
        stack.push(new int[] {r, c});
        while (!stack.isEmpty()) {
            int[] cell = stack.pop();
            r = cell[0];
            c = cell[1];
            if (r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == 0) continue;
            total += grid[r][c];
            grid[r][c] = 0;
            stack.push(new int[] {r + 1, c});
            stack.push(new int[] {r - 1, c});
            stack.push(new int[] {r, c + 1});
            stack.push(new int[] {r, c - 1});
        }
        return total;
    }

    public int countIslands(int[][] grid, int k) {
        m = grid.length;
        n = grid[0].length;
        int count = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++)
                // new land starts an island: test its total
                if (grid[r][c] > 0 && sink(grid, r, c) % k == 0) count++;
        return count;
    }
}
