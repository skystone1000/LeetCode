// ======================================================================
// 2076. Process Restricted Friend Requests
// Difficulty: Hard
// Tags: Union-Find, Graph Theory
// URL: https://leetcode.com/problems/process-restricted-friend-requests/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ======================================================================

// ----------------------------------------------------------------------
// Approach 1 of 2: Search Both Groups
// Time: O(q·(n + q + r)) Space: O(n + q)
// ----------------------------------------------------------------------
class Solution {
public:
    vector<vector<int>> friends;

    // mark everyone reachable from start
    vector<bool> group(int start, int n) {
        vector<bool> seen(n, false);
        seen[start] = true;
        vector<int> stack = {start};
        while (!stack.empty()) {
            int person = stack.back();
            stack.pop_back();
            for (int other : friends[person]) {
                if (!seen[other]) {
                    seen[other] = true;
                    stack.push_back(other);
                }
            }
        }
        return seen;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        friends.assign(n, {});
        vector<bool> result;
        for (auto& req : requests) {
            int u = req[0], v = req[1];
            vector<bool> inU = group(u, n);
            vector<bool> inV = group(v, n);
            bool ok = true;
            for (auto& r : restrictions) {
                int x = r[0], y = r[1];
                // x and y would end up in one group
                if ((inU[x] && inV[y]) || (inU[y] && inV[x])) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                friends[u].push_back(v);
                friends[v].push_back(u);
            }
            result.push_back(ok);
        }
        return result;
    }
};

// ----------------------------------------------------------------------
// Approach 2 of 2: Union-Find (optimal)
// Time: O(q·r·log n) Space: O(n)
// ----------------------------------------------------------------------
class Solution {
public:
    vector<int> parent;

    // follow parents up to the group's leader
    int find(int x) {
        while (parent[x] != x) {
            // point x at its grandparent
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
        vector<bool> result;
        for (auto& req : requests) {
            int a = find(req[0]);
            int b = find(req[1]);
            bool ok = true;
            for (auto& r : restrictions) {
                int rx = find(r[0]);
                int ry = find(r[1]);
                // this pair would join the two groups
                if ((rx == a && ry == b) || (rx == b && ry == a)) {
                    ok = false;
                    break;
                }
            }
            if (ok) parent[b] = a;
            result.push_back(ok);
        }
        return result;
    }
};

// ----------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------
class Solution {
public:
  vector<int> p;
  // walk up to the group's leader
  int find(int x) {
    while (p[x] != x) x = p[x] = p[p[x]];
    return x;
  }
  vector<bool> friendRequests(int n, vector<vector<int>>& rs,
                              vector<vector<int>>& qs) {
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    vector<bool> res;
    for (auto& q : qs) {
      int a = find(q[0]), b = find(q[1]);
      bool ok = true;
      for (auto& r : rs) {
        int x = find(r[0]), y = find(r[1]);
        if ((x == a && y == b) || (x == b && y == a)) ok = false;
      }
      if (ok) p[b] = a;
      res.push_back(ok);
    }
    return res;
  }
};
