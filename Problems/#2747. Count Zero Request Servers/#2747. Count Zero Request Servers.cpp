// ==========================================================================================
// 2747. Count Zero Request Servers
// Difficulty: Medium
// Tags: Array, Hash Table, Sliding Window, Sorting
// URL: https://leetcode.com/problems/count-zero-request-servers/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// ==========================================================================================

// ------------------------------------------------------------------------------------------
// Approach 1 of 2: Scan Every Log
// Time: O(Q · (n + L)) Space: O(n)
// ------------------------------------------------------------------------------------------
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        vector<int> ans;
        for (int q : queries) {
            // mark servers with a request from q - x to q
            vector<bool> busy(n + 1, false);
            int active = 0;
            for (auto& log : logs) {
                int server = log[0];
                int time = log[1];
                if (time >= q - x && time <= q && busy[server] == false) {
                    busy[server] = true;
                    active++;
                }
            }
            // everyone else got nothing
            ans.push_back(n - active);
        }
        return ans;
    }
};

// ------------------------------------------------------------------------------------------
// Approach 2 of 2: Sort, Then Slide a Window (optimal)
// Time: O(L log L + Q log Q) Space: O(n + Q)
// ------------------------------------------------------------------------------------------
class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        // sort the logs by time
        sort(logs.begin(), logs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        // answer the queries from earliest to latest
        int m = queries.size();
        vector<int> order(m);
        for (int i = 0; i < m; i++) order[i] = i;
        sort(order.begin(), order.end(), [&](int a, int b) {
            return queries[a] < queries[b];
        });
        int total = logs.size();
        vector<int> count(n + 1, 0);
        vector<int> ans(m);
        int active = 0;
        int left = 0;
        int right = 0;
        for (int i : order) {
            int q = queries[i];
            // add every log up to time q
            while (right < total && logs[right][1] <= q) {
                int server = logs[right][0];
                if (count[server] == 0) active++;
                count[server]++;
                right++;
            }
            // drop every log before time q - x
            while (left < right && logs[left][1] < q - x) {
                int server = logs[left][0];
                count[server]--;
                if (count[server] == 0) active--;
                left++;
            }
            // servers with no log in the window
            ans[i] = n - active;
        }
        return ans;
    }
};

// ------------------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------------------------
class Solution {
public:
  vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& q) {
    sort(logs.begin(), logs.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    vector<int> order(q.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int a, int b) { return q[a] < q[b]; });
    vector<int> cnt(n + 1), ans(q.size());
    int active = 0, l = 0, r = 0, total = logs.size();
    for (int i : order) {
      int t = q[i];
      for (; r < total && logs[r][1] <= t; r++)
        if (cnt[logs[r][0]]++ == 0) active++;
      for (; l < r && logs[l][1] < t - x; l++)
        if (--cnt[logs[l][0]] == 0) active--;
      ans[i] = n - active;
    }
    return ans;
  }
};
