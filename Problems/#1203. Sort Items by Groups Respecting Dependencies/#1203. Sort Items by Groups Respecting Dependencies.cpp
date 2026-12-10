// ============================================================================================
// 1203. Sort Items by Groups Respecting Dependencies
// Difficulty: Hard
// Tags: Depth-First Search, Breadth-First Search, Graph Theory, Topological Sort, Directed
// Acyclic Graph
// URL: https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// ============================================================================================

// --------------------------------------------------------------------------------------------
// Approach 1 of 2: DFS Topological Sort
// Time: O(n + m + E) Space: O(n + m + E)
// --------------------------------------------------------------------------------------------
class Solution {
public:
    vector<int> state;
    vector<int> finished;

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // an item with no group gets a group of its own
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m;
                m++;
            }
        }
        // edges point from the item before to the item after
        vector<vector<int>> itemNext(n);
        vector<vector<int>> groupNext(m);
        for (int i = 0; i < n; i++) {
            for (int before : beforeItems[i]) {
                itemNext[before].push_back(i);
                if (group[before] != group[i]) {
                    groupNext[group[before]].push_back(group[i]);
                }
            }
        }
        vector<int> itemOrder;
        vector<int> groupOrder;
        // a cycle means no order exists
        if (!dfsSort(itemNext, itemOrder)) return {};
        if (!dfsSort(groupNext, groupOrder)) return {};
        // items keep their sorted order inside each group
        vector<vector<int>> members(m);
        for (int item : itemOrder) members[group[item]].push_back(item);
        vector<int> result;
        for (int g : groupOrder) {
            for (int item : members[g]) result.push_back(item);
        }
        return result;
    }

    // state 0 = new, 1 = on the path, 2 = finished
    bool dfsSort(vector<vector<int>>& next, vector<int>& order) {
        state.assign(next.size(), 0);
        finished.clear();
        for (int v = 0; v < next.size(); v++) {
            if (state[v] == 0 && !visit(v, next)) return false;
        }
        // the last to finish comes first
        reverse(finished.begin(), finished.end());
        order = finished;
        return true;
    }

    bool visit(int v, vector<vector<int>>& next) {
        state[v] = 1;
        for (int w : next[v]) {
            // w is still on the path: a cycle
            if (state[w] == 1) return false;
            if (state[w] == 0 && !visit(w, next)) return false;
        }
        state[v] = 2;
        finished.push_back(v);
        return true;
    }
};

// --------------------------------------------------------------------------------------------
// Approach 2 of 2: Kahn's Two Sorts (optimal)
// Time: O(n + m + E) Space: O(n + m + E)
// --------------------------------------------------------------------------------------------
class Solution {
public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // an item with no group gets a group of its own
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m;
                m++;
            }
        }
        // edges point from the item before to the item after
        vector<vector<int>> itemNext(n);
        vector<int> itemIn(n, 0);
        vector<vector<int>> groupNext(m);
        vector<int> groupIn(m, 0);
        for (int i = 0; i < n; i++) {
            for (int before : beforeItems[i]) {
                itemNext[before].push_back(i);
                itemIn[i]++;
                if (group[before] != group[i]) {
                    groupNext[group[before]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }
        vector<int> itemOrder = kahnSort(itemNext, itemIn);
        vector<int> groupOrder = kahnSort(groupNext, groupIn);
        // a cycle leaves some node out of the order
        if (itemOrder.size() < n || groupOrder.size() < m) return {};
        // items keep their sorted order inside each group
        vector<vector<int>> members(m);
        for (int item : itemOrder) members[group[item]].push_back(item);
        vector<int> result;
        for (int g : groupOrder) {
            for (int item : members[g]) result.push_back(item);
        }
        return result;
    }

    // take nodes once nothing is left before them
    vector<int> kahnSort(vector<vector<int>>& next, vector<int>& inCount) {
        queue<int> q;
        for (int v = 0; v < inCount.size(); v++) {
            if (inCount[v] == 0) q.push(v);
        }
        vector<int> order;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            order.push_back(v);
            for (int w : next[v]) {
                inCount[w]--;
                if (inCount[w] == 0) q.push(w);
            }
        }
        return order;
    }
};

// --------------------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------------------------------------
class Solution {
public:
  vector<int> topo(vector<vector<int>>& g) {
    vector<int> in(g.size()), q;
    for (auto& e : g) for (int w : e) in[w]++;
    for (int v = 0; v < g.size(); v++) if (in[v] == 0) q.push_back(v);
    for (int i = 0; i < q.size(); i++)
      for (int w : g[q[i]]) if (--in[w] == 0) q.push_back(w);
    return q;
  }
  vector<int> sortItems(int n, int m, vector<int>& gp,
                        vector<vector<int>>& bef) {
    for (int& x : gp) if (x == -1) x = m++;
    vector<vector<int>> ig(n), gg(m), mem(m);
    for (int i = 0; i < n; i++) for (int b : bef[i]) {
      ig[b].push_back(i);
      if (gp[b] != gp[i]) gg[gp[b]].push_back(gp[i]);
    }
    vector<int> io = topo(ig), go = topo(gg), res;
    if (io.size() < n || go.size() < m) return {};
    for (int x : io) mem[gp[x]].push_back(x);
    for (int g : go) for (int x : mem[g]) res.push_back(x);
    return res;
  }
};
