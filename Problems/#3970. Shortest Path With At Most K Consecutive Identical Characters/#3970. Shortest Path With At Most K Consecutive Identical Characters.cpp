// ============================================================================
// 3970. Shortest Path With At Most K Consecutive Identical Characters
// Difficulty: Medium
// Tags: String, Graph Theory, Heap (Priority Queue), Shortest Path
// URL:
// https://leetcode.com/problems/shortest-path-with-at-most-k-consecutive-identical-characters/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ============================================================================

// ----------------------------------------------------------------------------
// Approach 1 of 2: Try Every Walk
// Time: O((n·k)!) Space: O(n·k + E)
// ----------------------------------------------------------------------------
class Solution {
    int n, k;
    string labels;
    // graph[u]: pairs of (next node, edge weight)
    vector<vector<pair<int, int>>> graph;
    // onWalk[node][run]: is this state already on the walk?
    vector<vector<bool>> onWalk;
    long long best = -1;

    void walk(int node, int run, long long cost) {
        // this walk already costs more than the best answer
        if (best != -1 && cost >= best) return;
        if (node == n - 1) {
            best = cost;
            return;
        }
        onWalk[node][run] = true;
        for (pair<int, int>& next : graph[node]) {
            int v = next.first;
            int newRun = 1;
            if (labels[v] == labels[node]) newRun = run + 1;
            // too many identical labels in a row
            if (newRun > k) continue;
            if (!onWalk[v][newRun]) walk(v, newRun, cost + next.second);
        }
        onWalk[node][run] = false;
    }

public:
    int shortestPath(int n, vector<vector<int>>& edges, string labels, int k) {
        this->n = n;
        this->k = k;
        this->labels = labels;
        graph.assign(n, {});
        for (vector<int>& e : edges) graph[e[0]].push_back({e[1], e[2]});
        onWalk.assign(n, vector<bool>(k + 1, false));
        walk(0, 1, 0);
        return best;
    }
};

// ----------------------------------------------------------------------------
// Approach 2 of 2: Dijkstra Over Run States (optimal)
// Time: O(k·E log(k·E)) Space: O(n·k + k·E)
// ----------------------------------------------------------------------------
class Solution {
public:
    int shortestPath(int n, vector<vector<int>>& edges, string labels, int k) {
        // graph[u]: pairs of (next node, edge weight)
        vector<vector<pair<int, int>>> graph(n);
        for (vector<int>& e : edges) graph[e[0]].push_back({e[1], e[2]});
        // best[node][run]: cheapest cost to stand on node
        // with its label repeated run times in a row
        vector<vector<long long>> best(n, vector<long long>(k + 1, LLONG_MAX));
        best[0][1] = 0;
        // heap entries: {cost, node, run}, cheapest on top
        priority_queue<vector<long long>, vector<vector<long long>>,
                       greater<vector<long long>>> heap;
        heap.push({0, 0, 1});
        while (!heap.empty()) {
            vector<long long> top = heap.top();
            heap.pop();
            long long cost = top[0];
            int node = top[1];
            int run = top[2];
            // a cheaper visit of this state came first
            if (cost > best[node][run]) continue;
            if (node == n - 1) return cost;
            for (pair<int, int>& next : graph[node]) {
                int v = next.first;
                int newRun = 1;
                if (labels[v] == labels[node]) newRun = run + 1;
                // too many identical labels in a row
                if (newRun > k) continue;
                long long newCost = cost + next.second;
                if (newCost < best[v][newRun]) {
                    best[v][newRun] = newCost;
                    heap.push({newCost, v, newRun});
                }
            }
        }
        return -1;
    }
};

// ----------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------------
class Solution {
public:
  int shortestPath(int n, vector<vector<int>>& edges, string lab, int k) {
    vector<vector<pair<int, int>>> g(n);
    for (auto& e : edges) g[e[0]].push_back({e[1], e[2]});
    // d[v][r]: cheapest cost at v with a run of r
    vector<vector<long long>> d(n, vector<long long>(k + 1, LLONG_MAX));
    priority_queue<vector<long long>, vector<vector<long long>>,
                   greater<vector<long long>>> pq;
    d[0][1] = 0;
    pq.push({0, 0, 1});
    while (!pq.empty()) {
      vector<long long> t = pq.top();
      pq.pop();
      long long c = t[0];
      int u = t[1];
      int r = t[2];
      if (c > d[u][r]) continue;
      if (u == n - 1) return c;
      for (auto& [v, w] : g[u]) {
        // same label: the run grows, else it resets
        int nr = lab[v] == lab[u] ? r + 1 : 1;
        if (nr > k || c + w >= d[v][nr]) continue;
        d[v][nr] = c + w;
        pq.push({c + w, v, nr});
      }
    }
    return -1;
  }
};
