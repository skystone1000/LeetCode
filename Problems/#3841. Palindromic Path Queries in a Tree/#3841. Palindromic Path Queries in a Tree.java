// ========================================================================================
// 3841. Palindromic Path Queries in a Tree
// Difficulty: Hard
// Tags: Array, String, Divide and Conquer, Bit Manipulation, Tree, Depth-First Search,
// Binary Indexed Tree, Segment Tree
// URL: https://leetcode.com/problems/palindromic-path-queries-in-a-tree/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ========================================================================================

// ----------------------------------------------------------------------------------------
// Approach 1 of 2: Walk Each Path
// Time: O(n * q) Space: O(n)
// ----------------------------------------------------------------------------------------
class Solution {
    public List<Boolean> palindromePath(int n, int[][] edges, String s, String[] queries) {
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) {
            adj.get(e[0]).add(e[1]);
            adj.get(e[1]).add(e[0]);
        }
        // root at 0: every node's parent and depth
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        int[] depth = new int[n];
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(0);
        while (!stack.isEmpty()) {
            int v = stack.pop();
            for (int w : adj.get(v)) {
                if (w == parent[v]) continue;
                parent[w] = v;
                depth[w] = depth[v] + 1;
                stack.push(w);
            }
        }
        char[] letters = s.toCharArray();
        List<Boolean> answer = new ArrayList<>();
        for (String q : queries) {
            String[] parts = q.split(" ");
            if (parts[0].equals("update")) {
                letters[Integer.parseInt(parts[1])] = parts[2].charAt(0);
                continue;
            }
            int u = Integer.parseInt(parts[1]);
            int v = Integer.parseInt(parts[2]);
            // bit b on: letter b seen an odd number of times
            int mask = 0;
            // step the deeper end up until the two meet
            while (u != v) {
                if (depth[u] >= depth[v]) {
                    mask ^= 1 << (letters[u] - 'a');
                    u = parent[u];
                } else {
                    mask ^= 1 << (letters[v] - 'a');
                    v = parent[v];
                }
            }
            // the meeting node is on the path too
            mask ^= 1 << (letters[u] - 'a');
            // a palindrome has at most one odd letter
            int oddLetters = 0;
            for (int b = 0; b < 26; b++) {
                if (((mask >> b) & 1) == 1) oddLetters++;
            }
            answer.add(oddLetters <= 1);
        }
        return answer;
    }
}

// ----------------------------------------------------------------------------------------
// Approach 2 of 2: Root Masks With a Segment Tree (optimal)
// Time: O((n + q) log n) Space: O(n log n)
// ----------------------------------------------------------------------------------------
class Solution {
    private int n;
    // tag[node]: XOR waiting at a segment tree node
    private int[] tag;
    // up[k][v]: the ancestor 2^k steps above v
    private int[][] up;
    private int[] depth, start, size, letter;

    // XOR delta into every position from l to r
    private void update(int node, int lo, int hi, int l, int r, int delta) {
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
    private int pointValue(int node, int lo, int hi, int pos) {
        if (lo == hi) return tag[node];
        int mid = (lo + hi) / 2;
        if (pos <= mid) return tag[node] ^ pointValue(2 * node, lo, mid, pos);
        return tag[node] ^ pointValue(2 * node + 1, mid + 1, hi, pos);
    }

    // a node's letter flips the mask of its whole subtree
    private void flipSubtree(int v, int delta) {
        update(1, 0, n - 1, start[v], start[v] + size[v] - 1, delta);
    }

    // parity mask of the letters from the root down to v
    private int rootMask(int v) {
        return pointValue(1, 0, n - 1, start[v]);
    }

    private int lca(int u, int v) {
        if (depth[u] < depth[v]) {
            int t = u;
            u = v;
            v = t;
        }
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

    public List<Boolean> palindromePath(int n, int[][] edges, String s, String[] queries) {
        this.n = n;
        List<List<Integer>> adj = new ArrayList<>();
        for (int i = 0; i < n; i++) adj.add(new ArrayList<>());
        for (int[] e : edges) {
            adj.get(e[0]).add(e[1]);
            adj.get(e[1]).add(e[0]);
        }
        // DFS order from root 0: a subtree is one block
        int[] parent = new int[n];
        Arrays.fill(parent, -1);
        depth = new int[n];
        int[] order = new int[n];
        int placed = 0;
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(0);
        while (!stack.isEmpty()) {
            int v = stack.pop();
            order[placed++] = v;
            for (int w : adj.get(v)) {
                if (w == parent[v]) continue;
                parent[w] = v;
                depth[w] = depth[v] + 1;
                stack.push(w);
            }
        }
        // start[v]: v's place in the order
        start = new int[n];
        size = new int[n];
        Arrays.fill(size, 1);
        for (int i = 0; i < n; i++) start[order[i]] = i;
        for (int i = n - 1; i > 0; i--) size[parent[order[i]]] += size[order[i]];
        // binary lifting table for the LCA
        up = new int[17][n];
        for (int v = 1; v < n; v++) up[0][v] = parent[v];
        for (int k = 1; k < 17; k++) {
            for (int v = 0; v < n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
        }
        // every letter starts as a subtree flip
        tag = new int[4 * n];
        letter = new int[n];
        for (int v = 0; v < n; v++) {
            letter[v] = 1 << (s.charAt(v) - 'a');
            flipSubtree(v, letter[v]);
        }
        List<Boolean> answer = new ArrayList<>();
        for (String q : queries) {
            String[] parts = q.split(" ");
            if (parts[0].equals("update")) {
                int u = Integer.parseInt(parts[1]);
                int newLetter = 1 << (parts[2].charAt(0) - 'a');
                // swap the old letter out, the new one in
                flipSubtree(u, letter[u] ^ newLetter);
                letter[u] = newLetter;
                continue;
            }
            int u = Integer.parseInt(parts[1]);
            int v = Integer.parseInt(parts[2]);
            // shared part cancels; add the LCA back
            int mask = rootMask(u) ^ rootMask(v) ^ letter[lca(u, v)];
            // a palindrome has at most one odd letter
            int oddLetters = 0;
            for (int b = 0; b < 26; b++) {
                if (((mask >> b) & 1) == 1) oddLetters++;
            }
            answer.add(oddLetters <= 1);
        }
        return answer;
    }
}
