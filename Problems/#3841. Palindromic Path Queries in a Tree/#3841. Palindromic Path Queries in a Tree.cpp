// ==============================================================================
// 3841. Palindromic Path Queries in a Tree
// Difficulty: Hard
// Tags: Array, String, Divide and Conquer, Bit Manipulation, Tree, Depth-First
// Search, Binary Indexed Tree, Segment Tree
// URL: https://leetcode.com/problems/palindromic-path-queries-in-a-tree/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==============================================================================

// ------------------------------------------------------------------------------
// Approach 1 of 2: Walk Each Path
// Time: O(n * q) Space: O(n)
// ------------------------------------------------------------------------------
class Solution {
public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges,
                                string s, vector<string>& queries) {
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        // root at 0: every node's parent and depth
        vector<int> parent(n, -1), depth(n, 0);
        vector<int> stack = {0};
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int w : adj[v]) {
                if (w == parent[v]) continue;
                parent[w] = v;
                depth[w] = depth[v] + 1;
                stack.push_back(w);
            }
        }
        vector<bool> answer;
        for (string& q : queries) {
            stringstream in(q);
            string type;
            in >> type;
            if (type == "update") {
                int u;
                char c;
                in >> u >> c;
                s[u] = c;
                continue;
            }
            int u, v;
            in >> u >> v;
            // bit b on: letter b seen an odd number of times
            int mask = 0;
            // step the deeper end up until the two meet
            while (u != v) {
                if (depth[u] >= depth[v]) {
                    mask ^= 1 << (s[u] - 'a');
                    u = parent[u];
                } else {
                    mask ^= 1 << (s[v] - 'a');
                    v = parent[v];
                }
            }
            // the meeting node is on the path too
            mask ^= 1 << (s[u] - 'a');
            // a palindrome has at most one odd letter
            int oddLetters = 0;
            for (int b = 0; b < 26; b++) {
                if ((mask >> b) & 1) oddLetters++;
            }
            answer.push_back(oddLetters <= 1);
        }
        return answer;
    }
};

// ------------------------------------------------------------------------------
// Approach 2 of 2: Root Masks With a Segment Tree (optimal)
// Time: O((n + q) log n) Space: O(n log n)
// ------------------------------------------------------------------------------
class Solution {
    int n;
    // tag[node]: XOR waiting at a segment tree node
    vector<int> tag;
    // up[k][v]: the ancestor 2^k steps above v
    vector<vector<int>> up;
    vector<int> depth, start, size, letter;

    // XOR delta into every position from l to r
    void update(int node, int lo, int hi, int l, int r, int delta) {
        if (r < lo || hi < l) return;
        if (l <= lo && hi <= r) {
            tag[node] ^= delta;
            return;
        }
        int mid = (lo + hi) / 2;
        update(2 * node, lo, mid, l, r, delta);
        update(2 * node + 1, mid + 1, hi, l, r, delta);
    }

    // XOR of the tags on the way down to pos
    int pointValue(int node, int lo, int hi, int pos) {
        if (lo == hi) return tag[node];
        int mid = (lo + hi) / 2;
        if (pos <= mid) return tag[node] ^ pointValue(2 * node, lo, mid, pos);
        return tag[node] ^ pointValue(2 * node + 1, mid + 1, hi, pos);
    }

    // a node's letter flips the mask of its whole subtree
    void flipSubtree(int v, int delta) {
        update(1, 0, n - 1, start[v], start[v] + size[v] - 1, delta);
    }

    // parity mask of the letters from the root down to v
    int rootMask(int v) {
        return pointValue(1, 0, n - 1, start[v]);
    }

    int lca(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        // lift u up to v's depth
        for (int k = 16; k >= 0; k--) {
            if (depth[u] - (1 << k) >= depth[v]) u = up[k][u];
        }
        if (u == v) return u;
        // lift both while their ancestors differ
        for (int k = 16; k >= 0; k--) {
            if (up[k][u] != up[k][v]) {
                u = up[k][u];
                v = up[k][v];
            }
        }
        return up[0][u];
    }

public:
    vector<bool> palindromePath(int n, vector<vector<int>>& edges,
                                string s, vector<string>& queries) {
        this->n = n;
        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        // DFS order from root 0: a subtree is one block
        vector<int> parent(n, -1), order;
        depth.assign(n, 0);
        vector<int> stack = {0};
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            order.push_back(v);
            for (int w : adj[v]) {
                if (w == parent[v]) continue;
                parent[w] = v;
                depth[w] = depth[v] + 1;
                stack.push_back(w);
            }
        }
        // start[v]: v's place in the order
        start.assign(n, 0);
        size.assign(n, 1);
        for (int i = 0; i < n; i++) start[order[i]] = i;
        for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
        // binary lifting table for the LCA
        up.assign(17, vector<int>(n, 0));
        for (int v = 1; v < n; v++) up[0][v] = parent[v];
        for (int k = 1; k < 17; k++) {
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        }
        // every letter starts as a subtree flip
        tag.assign(4 * n, 0);
        letter.assign(n, 0);
        for (int v = 0; v < n; v++) {
            letter[v] = 1 << (s[v] - 'a');
            flipSubtree(v, letter[v]);
        }
        vector<bool> answer;
        for (string& q : queries) {
            stringstream in(q);
            string type;
            in >> type;
            if (type == "update") {
                int u;
                char c;
                in >> u >> c;
                int newLetter = 1 << (c - 'a');
                // swap the old letter out, the new one in
                flipSubtree(u, letter[u] ^ newLetter);
                letter[u] = newLetter;
                continue;
            }
            int u, v;
            in >> u >> v;
            // shared part cancels; add the LCA back
            int mask = rootMask(u) ^ rootMask(v) ^ letter[lca(u, v)];
            // a palindrome has at most one odd letter
            int oddLetters = 0;
            for (int b = 0; b < 26; b++) {
                if ((mask >> b) & 1) oddLetters++;
            }
            answer.push_back(oddLetters <= 1);
        }
        return answer;
    }
};

// ------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------------
class Solution {
  int n;
  vector<int> tag, depth, start, size, letter;
  vector<vector<int>> up;
  // XOR d into every position from l to r
  void update(int x, int lo, int hi, int l, int r, int d) {
    if (r < lo || hi < l) return;
    if (l <= lo && hi <= r) { tag[x] ^= d; return; }
    int mid = (lo + hi) / 2;
    update(2 * x, lo, mid, l, r, d);
    update(2 * x + 1, mid + 1, hi, l, r, d);
  }
  // XOR of the tags on the way down to p
  int pointValue(int x, int lo, int hi, int p) {
    if (lo == hi) return tag[x];
    int mid = (lo + hi) / 2;
    if (p <= mid) return tag[x] ^ pointValue(2 * x, lo, mid, p);
    return tag[x] ^ pointValue(2 * x + 1, mid + 1, hi, p);
  }
  // a letter flips the mask of its whole subtree
  void flip(int v, int d) {
    update(1, 0, n - 1, start[v], start[v] + size[v] - 1, d);
  }
  // parity of the letters from the root to v
  int rootMask(int v) {
    return pointValue(1, 0, n - 1, start[v]);
  }
  int lca(int u, int v) {
    if (depth[u] < depth[v]) swap(u, v);
    for (int k = 16; k >= 0; k--)
      if (depth[u] - (1 << k) >= depth[v]) u = up[k][u];
    if (u == v) return u;
    for (int k = 16; k >= 0; k--)
      if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
  }
public:
  vector<bool> palindromePath(int n, vector<vector<int>>& edges,
                              string s, vector<string>& queries) {
    this->n = n;
    vector<vector<int>> adj(n);
    for (auto& e : edges) {
      adj[e[0]].push_back(e[1]);
      adj[e[1]].push_back(e[0]);
    }
    // DFS order: every subtree is one block
    vector<int> parent(n, -1);
    vector<int> order;
    vector<int> stack = {0};
    depth.assign(n, 0);
    while (!stack.empty()) {
      int v = stack.back();
      stack.pop_back();
      order.push_back(v);
      for (int w : adj[v]) {
        if (w == parent[v]) continue;
        parent[w] = v;
        depth[w] = depth[v] + 1;
        stack.push_back(w);
      }
    }
    start.assign(n, 0);
    size.assign(n, 1);
    for (int i = 0; i < n; i++) start[order[i]] = i;
    for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
    up.assign(17, vector<int>(n, 0));
    for (int v = 1; v < n; v++) up[0][v] = parent[v];
    for (int k = 1; k < 17; k++)
      for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    // each letter flips its whole subtree
    tag.assign(4 * n, 0);
    letter.assign(n, 0);
    for (int v = 0; v < n; v++) {
      letter[v] = 1 << (s[v] - 'a');
      flip(v, letter[v]);
    }
    vector<bool> answer;
    for (string& q : queries) {
      stringstream in(q);
      string type;
      int u;
      in >> type >> u;
      if (type == "update") {
        char c;
        in >> c;
        int now = 1 << (c - 'a');
        flip(u, letter[u] ^ now);
        letter[u] = now;
        continue;
      }
      int v;
      in >> v;
      // the shared part cancels; add the LCA back
      int mask = rootMask(u) ^ rootMask(v) ^ letter[lca(u, v)];
      int odd = 0;
      for (int b = 0; b < 26; b++)
        if ((mask >> b) & 1) odd++;
      answer.push_back(odd <= 1);
    }
    return answer;
  }
};
