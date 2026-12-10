// =======================================================================
// 1202. Smallest String With Swaps
// Difficulty: Medium
// Tags: Array, Hash Table, String, Depth-First Search, Breadth-First
// Search, Union-Find, Sorting
// URL: https://leetcode.com/problems/smallest-string-with-swaps/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =======================================================================

// -----------------------------------------------------------------------
// Approach 1 of 2: DFS Components
// Time: O(n log n + m) Space: O(n + m)
// -----------------------------------------------------------------------
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<vector<int>> graph(n);
        for (auto& p : pairs) {
            graph[p[0]].push_back(p[1]);
            graph[p[1]].push_back(p[0]);
        }
        vector<bool> seen(n, false);
        string result = s;
        for (int start = 0; start < n; start++) {
            if (seen[start]) continue;
            // collect every index linked to start
            seen[start] = true;
            vector<int> stack = {start};
            vector<int> group;
            while (!stack.empty()) {
                int i = stack.back();
                stack.pop_back();
                group.push_back(i);
                for (int j : graph[i]) {
                    if (!seen[j]) {
                        seen[j] = true;
                        stack.push_back(j);
                    }
                }
            }
            // smallest letters go to smallest indices
            sort(group.begin(), group.end());
            string letters = "";
            for (int i : group) letters += s[i];
            sort(letters.begin(), letters.end());
            for (int k = 0; k < group.size(); k++) {
                result[group[k]] = letters[k];
            }
        }
        return result;
    }
};

// -----------------------------------------------------------------------
// Approach 2 of 2: Union-Find (optimal)
// Time: O((n + m) log n) Space: O(n)
// -----------------------------------------------------------------------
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

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
        // join the groups of every pair
        for (auto& p : pairs) {
            parent[find(p[1])] = find(p[0]);
        }
        // collect each group's letters
        vector<string> letters(n);
        for (int i = 0; i < n; i++) letters[find(i)] += s[i];
        for (int i = 0; i < n; i++) {
            sort(letters[i].begin(), letters[i].end());
        }
        // each group hands out its letters in order
        vector<int> used(n, 0);
        string result = s;
        for (int i = 0; i < n; i++) {
            int leader = find(i);
            result[i] = letters[leader][used[leader]];
            used[leader]++;
        }
        return result;
    }
};

// -----------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------------------------
class Solution {
public:
  vector<int> p;
  int find(int x) {
    while (p[x] != x) x = p[x] = p[p[x]];
    return x;
  }
  string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
    int n = s.size();
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    for (auto& q : pairs) p[find(q[1])] = find(q[0]);
    vector<string> g(n);
    for (int i = 0; i < n; i++) g[find(i)] += s[i];
    for (auto& v : g) sort(v.rbegin(), v.rend());
    for (int i = 0; i < n; i++) {
      s[i] = g[find(i)].back();
      g[find(i)].pop_back();
    }
    return s;
  }
};
