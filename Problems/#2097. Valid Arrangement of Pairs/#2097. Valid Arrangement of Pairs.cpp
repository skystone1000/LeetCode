// =================================================================================
// 2097. Valid Arrangement of Pairs
// Difficulty: Hard
// Tags: Array, Depth-First Search, Graph Theory, Eulerian Circuit, Eulerian Path,
// Semi-Eulerian Graph
// URL: https://leetcode.com/problems/valid-arrangement-of-pairs/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// =================================================================================

// ---------------------------------------------------------------------------------
// Approach 1 of 2: Backtracking
// Time: O(n!) Space: O(n)
// ---------------------------------------------------------------------------------
class Solution {
public:
    vector<bool> used;
    vector<vector<int>> result;

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        used.assign(pairs.size(), false);
        extend(pairs, -1);
        return result;
    }

    // add pairs one by one; undo on a dead end
    bool extend(vector<vector<int>>& pairs, int end) {
        if (result.size() == pairs.size()) return true;
        for (int i = 0; i < pairs.size(); i++) {
            if (used[i]) continue;
            if (end != -1 && pairs[i][0] != end) continue;
            used[i] = true;
            result.push_back(pairs[i]);
            if (extend(pairs, pairs[i][1])) return true;
            used[i] = false;
            result.pop_back();
        }
        return false;
    }
};

// ---------------------------------------------------------------------------------
// Approach 2 of 2: Hierholzer's Walk (optimal)
// Time: O(n) Space: O(n)
// ---------------------------------------------------------------------------------
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // each pair is an arrow from start to end
        unordered_map<int, vector<int>> outEdges;
        unordered_map<int, int> balance;
        for (auto& p : pairs) {
            outEdges[p[0]].push_back(p[1]);
            balance[p[0]]++;
            balance[p[1]]--;
        }
        // start where out is one more than in
        int start = pairs[0][0];
        for (auto& [node, diff] : balance) {
            if (diff == 1) {
                start = node;
                break;
            }
        }
        // follow unused arrows; a stuck node joins the path
        vector<int> stack = {start};
        vector<int> path;
        while (!stack.empty()) {
            int node = stack.back();
            if (!outEdges[node].empty()) {
                stack.push_back(outEdges[node].back());
                outEdges[node].pop_back();
            } else {
                path.push_back(node);
                stack.pop_back();
            }
        }
        reverse(path.begin(), path.end());
        // neighbours on the path form the pairs
        vector<vector<int>> result;
        for (int i = 0; i + 1 < path.size(); i++) {
            result.push_back({path[i], path[i + 1]});
        }
        return result;
    }
};

// ---------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------------
class Solution {
public:
  vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
    unordered_map<int, vector<int>> g;
    unordered_map<int, int> bal;
    for (auto& p : pairs) g[p[0]].push_back(p[1]), bal[p[0]]++, bal[p[1]]--;
    int start = pairs[0][0];
    for (auto& [v, d] : bal) if (d == 1) start = v;
    vector<int> st = {start};
    vector<int> path;
    while (!st.empty()) {
      int v = st.back();
      if (g[v].empty()) { path.push_back(v); st.pop_back(); }
      else { st.push_back(g[v].back()); g[v].pop_back(); }
    }
    vector<vector<int>> res;
    for (int i = path.size() - 1; i > 0; i--) res.push_back({path[i], path[i - 1]});
    return res;
  }
};
