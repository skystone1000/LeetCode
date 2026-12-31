// ================================================
// 1791. Find Center of Star Graph
// Difficulty: Easy
// Tags: Graph Theory
// URL:
// https://leetcode.com/problems/find-center-of-star-graph/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ================================================

// ------------------------------------------------
// Approach 1 of 2: Count Every Degree
// Time: O(n) Space: O(n)
// ------------------------------------------------
class Solution {
    public int findCenter(int[][] edges) {
        // n nodes means n - 1 edges
        int n = edges.length + 1;
        // degree[v] = edges touching v
        int[] degree = new int[n + 1];
        for (int[] e : edges) {
            degree[e[0]]++;
            degree[e[1]]++;
        }
        // the center touches every edge
        for (int v = 1; v <= n; v++) {
            if (degree[v] == n - 1) {
                return v;
            }
        }
        return -1;
    }
}

// ------------------------------------------------
// Approach 2 of 2: Compare the First Two Edges
// (optimal)
// Time: O(1) Space: O(1)
// ------------------------------------------------
class Solution {
    public int findCenter(int[][] edges) {
        // the center is in every edge,
        // so it is in the first two
        int a = edges[0][0];
        int b = edges[0][1];
        // the end that edges[1] shares
        if (a == edges[1][0] || a == edges[1][1]) {
            return a;
        }
        return b;
    }
}
