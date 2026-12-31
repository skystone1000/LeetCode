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
public:
    int findCenter(vector<vector<int>>& edges) {
        // n nodes means n - 1 edges
        int n = edges.size() + 1;
        // degree[v] = edges touching v
        vector<int> degree(n + 1, 0);
        for (auto& e : edges) {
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
};

// ------------------------------------------------
// Approach 2 of 2: Compare the First Two Edges
// (optimal)
// Time: O(1) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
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
};

// ------------------------------------------------
// Compact: the version shown in the 60-second
// Short
// ------------------------------------------------
class Solution {
public:
  int findCenter(vector<vector<int>>& e) {
    // the center is in every edge
    int a = e[0][0];
    int b = e[0][1];
    // so the first two edges share it
    if (a == e[1][0] || a == e[1][1])
      return a;
    return b;
  }
};
