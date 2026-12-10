// ==============================================================
// 3331. Find Subtree Sizes After Changes
// Difficulty: Medium
// Tags: Array, Hash Table, String, Tree, Depth-First Search
// URL:
// https://leetcode.com/problems/find-subtree-sizes-after-changes/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==============================================================

// --------------------------------------------------------------
// Approach 1 of 2: Walk Up From Every Node
// Time: O(n²) Space: O(n)
// --------------------------------------------------------------
class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<int> newParent = parent;
        for (int x = 1; x < n; x++) {
            // walk up until a node with the same letter
            int y = parent[x];
            while (y != -1 && s[y] != s[x]) {
                y = parent[y];
            }
            if (y != -1) {
                newParent[x] = y;
            }
        }
        // every node counts itself
        vector<int> size(n, 1);
        for (int x = 1; x < n; x++) {
            // add x to every ancestor in the new tree
            int y = newParent[x];
            while (y != -1) {
                size[y]++;
                y = newParent[y];
            }
        }
        return size;
    }
};

// --------------------------------------------------------------
// Approach 2 of 2: Nearest Letter Table (optimal)
// Time: O(n) Space: O(n)
// --------------------------------------------------------------
class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> children(n);
        for (int x = 1; x < n; x++) {
            children[parent[x]].push_back(x);
        }
        // order: every parent before its children
        vector<int> order = {0};
        for (int i = 0; i < n; i++) {
            for (int child : children[order[i]]) {
                order.push_back(child);
            }
        }
        // nearest[x][c]: closest c at or above x
        vector<vector<int>> nearest(n);
        nearest[0] = vector<int>(26, -1);
        nearest[0][s[0] - 'a'] = 0;
        vector<int> newParent = parent;
        for (int i = 1; i < n; i++) {
            int x = order[i];
            int c = s[x] - 'a';
            vector<int>& above = nearest[parent[x]];
            if (above[c] != -1) {
                newParent[x] = above[c];
            }
            // copy the parent's row, then write x in
            nearest[x] = above;
            nearest[x][c] = x;
        }
        // backwards: children finish before parents
        vector<int> size(n, 1);
        for (int i = n - 1; i >= 1; i--) {
            int x = order[i];
            size[newParent[x]] += size[x];
        }
        return size;
    }
};

// --------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------
class Solution {
public:
  vector<int> findSubtreeSizes(vector<int>& p, string s) {
    int n = p.size();
    vector<vector<int>> kids(n), near(n, vector<int>(26, -1));
    for (int x = 1; x < n; x++) kids[p[x]].push_back(x);
    vector<int> ord = {0}, np = p, sz(n, 1);
    for (int i = 0; i < n; i++)
      for (int k : kids[ord[i]]) ord.push_back(k);
    near[0][s[0] - 'a'] = 0;
    for (int i = 1; i < n; i++) {
      int x = ord[i], c = s[x] - 'a';
      if (near[p[x]][c] != -1) np[x] = near[p[x]][c];
      near[x] = near[p[x]];
      near[x][c] = x;
    }
    for (int i = n - 1; i > 0; i--) sz[np[ord[i]]] += sz[ord[i]];
    return sz;
  }
};
