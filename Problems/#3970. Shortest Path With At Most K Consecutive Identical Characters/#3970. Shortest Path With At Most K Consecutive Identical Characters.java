// ==========================================================================================
// 3970. Shortest Path With At Most K Consecutive Identical Characters
// Difficulty: Medium
// Tags: String, Graph Theory, Heap (Priority Queue), Shortest Path
// URL:
// https://leetcode.com/problems/shortest-path-with-at-most-k-consecutive-identical-characters/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// ==========================================================================================

// ------------------------------------------------------------------------------------------
// Approach 1 of 2: Try Every Walk
// Time: O((n·k)!) Space: O(n·k + E)
// ------------------------------------------------------------------------------------------
class Solution {
    int n, k;
    String labels;
    // graph[u]: arrays of {next node, edge weight}
    List<List<int[]>> graph;
    // onWalk[node][run]: is this state already on the walk?
    boolean[][] onWalk;
    long best = -1;

    public int shortestPath(int n, int[][] edges, String labels, int k) {
        this.n = n;
        this.k = k;
        this.labels = labels;
        graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (int[] e : edges) graph.get(e[0]).add(new int[] {e[1], e[2]});
        onWalk = new boolean[n][k + 1];
        walk(0, 1, 0);
        return (int) best;
    }

    void walk(int node, int run, long cost) {
        // this walk already costs more than the best answer
        if (best != -1 && cost >= best) return;
        if (node == n - 1) {
            best = cost;
            return;
        }
        onWalk[node][run] = true;
        for (int[] next : graph.get(node)) {
            int v = next[0];
            int newRun = 1;
            if (labels.charAt(v) == labels.charAt(node)) newRun = run + 1;
            // too many identical labels in a row
            if (newRun > k) continue;
            if (!onWalk[v][newRun]) walk(v, newRun, cost + next[1]);
        }
        onWalk[node][run] = false;
    }
}

// ------------------------------------------------------------------------------------------
// Approach 2 of 2: Dijkstra Over Run States (optimal)
// Time: O(k·E log(k·E)) Space: O(n·k + k·E)
// ------------------------------------------------------------------------------------------
class Solution {
    public int shortestPath(int n, int[][] edges, String labels, int k) {
        // graph[u]: arrays of {next node, edge weight}
        List<List<int[]>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (int[] e : edges) graph.get(e[0]).add(new int[] {e[1], e[2]});
        // best[node][run]: cheapest cost to stand on node
        // with its label repeated run times in a row
        long[][] best = new long[n][k + 1];
        for (long[] row : best) Arrays.fill(row, Long.MAX_VALUE);
        best[0][1] = 0;
        // heap entries: {cost, node, run}, cheapest on top
        PriorityQueue<long[]> heap = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        heap.add(new long[] {0, 0, 1});
        while (!heap.isEmpty()) {
            long[] top = heap.poll();
            long cost = top[0];
            int node = (int) top[1];
            int run = (int) top[2];
            // a cheaper visit of this state came first
            if (cost > best[node][run]) continue;
            if (node == n - 1) return (int) cost;
            for (int[] next : graph.get(node)) {
                int v = next[0];
                int newRun = 1;
                if (labels.charAt(v) == labels.charAt(node)) newRun = run + 1;
                // too many identical labels in a row
                if (newRun > k) continue;
                long newCost = cost + next[1];
                if (newCost < best[v][newRun]) {
                    best[v][newRun] = newCost;
                    heap.add(new long[] {newCost, v, newRun});
                }
            }
        }
        return -1;
    }
}
