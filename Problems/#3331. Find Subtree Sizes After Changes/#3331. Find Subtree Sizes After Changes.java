// ========================================================
// 3331. Find Subtree Sizes After Changes
// Difficulty: Medium
// Tags: Array, Hash Table, String, Tree, Depth-First
// Search
// URL:
// https://leetcode.com/problems/find-subtree-sizes-after-changes/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// ========================================================

// --------------------------------------------------------
// Approach 1 of 2: Walk Up From Every Node
// Time: O(n²) Space: O(n)
// --------------------------------------------------------
class Solution {
    public int[] findSubtreeSizes(int[] parent, String s) {
        int n = parent.length;
        int[] newParent = parent.clone();
        for (int x = 1; x < n; x++) {
            // walk up until a node with the same letter
            int y = parent[x];
            while (y != -1 && s.charAt(y) != s.charAt(x)) {
                y = parent[y];
            }
            if (y != -1) {
                newParent[x] = y;
            }
        }
        // every node counts itself
        int[] size = new int[n];
        Arrays.fill(size, 1);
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
}

// --------------------------------------------------------
// Approach 2 of 2: Nearest Letter Table (optimal)
// Time: O(n) Space: O(n)
// --------------------------------------------------------
class Solution {
    public int[] findSubtreeSizes(int[] parent, String s) {
        int n = parent.length;
        List<List<Integer>> children = new ArrayList<>();
        for (int x = 0; x < n; x++) {
            children.add(new ArrayList<>());
        }
        for (int x = 1; x < n; x++) {
            children.get(parent[x]).add(x);
        }
        // order: every parent before its children
        int[] order = new int[n];
        int filled = 1;
        for (int i = 0; i < n; i++) {
            for (int child : children.get(order[i])) {
                order[filled] = child;
                filled++;
            }
        }
        // nearest[x][c]: closest c at or above x
        int[][] nearest = new int[n][];
        nearest[0] = new int[26];
        Arrays.fill(nearest[0], -1);
        nearest[0][s.charAt(0) - 'a'] = 0;
        int[] newParent = parent.clone();
        for (int i = 1; i < n; i++) {
            int x = order[i];
            int c = s.charAt(x) - 'a';
            int[] above = nearest[parent[x]];
            if (above[c] != -1) {
                newParent[x] = above[c];
            }
            // copy the parent's row, then write x in
            nearest[x] = above.clone();
            nearest[x][c] = x;
        }
        // backwards: children finish before parents
        int[] size = new int[n];
        Arrays.fill(size, 1);
        for (int i = n - 1; i >= 1; i--) {
            int x = order[i];
            size[newParent[x]] += size[x];
        }
        return size;
    }
}
