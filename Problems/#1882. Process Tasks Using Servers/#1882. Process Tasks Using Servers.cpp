// ==========================================================================
// 1882. Process Tasks Using Servers
// Difficulty: Medium
// Tags: Array, Heap (Priority Queue)
// URL: https://leetcode.com/problems/process-tasks-using-servers/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==========================================================================

// --------------------------------------------------------------------------
// Approach 1 of 2: Scan Every Server
// Time: O(m · n) Space: O(n)
// --------------------------------------------------------------------------
class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        int n = servers.size();
        int m = tasks.size();
        // the second each server is free again
        vector<long long> freeAt(n, 0);
        vector<int> ans(m);
        long long time = 0;
        for (int j = 0; j < m; j++) {
            // task j arrives at second j
            time = max(time, (long long)j);
            // nobody free: wait for the first release
            long long earliest = freeAt[0];
            for (int i = 1; i < n; i++) {
                earliest = min(earliest, freeAt[i]);
            }
            time = max(time, earliest);
            // lightest free server, lowest index on a tie
            int best = -1;
            for (int i = 0; i < n; i++) {
                if (freeAt[i] > time) continue;
                if (best == -1 || servers[i] < servers[best]) {
                    best = i;
                }
            }
            ans[j] = best;
            freeAt[best] = time + tasks[j];
        }
        return ans;
    }
};

// --------------------------------------------------------------------------
// Approach 2 of 2: Two Heaps (optimal)
// Time: O((n + m) log n) Space: O(n)
// --------------------------------------------------------------------------
class Solution {
public:
    vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
        using Item = pair<long long, int>;
        // free servers by (weight, index)
        priority_queue<Item, vector<Item>, greater<Item>> freeServers;
        // busy servers by (free time, index)
        priority_queue<Item, vector<Item>, greater<Item>> busyServers;
        int n = servers.size();
        int m = tasks.size();
        for (int i = 0; i < n; i++) {
            freeServers.push({servers[i], i});
        }
        vector<int> ans(m);
        long long time = 0;
        for (int j = 0; j < m; j++) {
            // task j arrives at second j
            time = max(time, (long long)j);
            // nobody free: jump to the next release
            if (freeServers.empty()) {
                time = max(time, busyServers.top().first);
            }
            // release every server done by now
            while (!busyServers.empty() && busyServers.top().first <= time) {
                int i = busyServers.top().second;
                busyServers.pop();
                freeServers.push({servers[i], i});
            }
            // the lightest free server takes task j
            int i = freeServers.top().second;
            freeServers.pop();
            ans[j] = i;
            busyServers.push({time + tasks[j], i});
        }
        return ans;
    }
};

// --------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------------------
class Solution {
public:
  vector<int> assignTasks(vector<int>& servers, vector<int>& tasks) {
    using Item = pair<long long, int>;
    priority_queue<Item, vector<Item>, greater<Item>> freeQ, busyQ;
    for (int i = 0; i < servers.size(); i++) freeQ.push({servers[i], i});
    vector<int> ans(tasks.size());
    long long t = 0;
    for (int j = 0; j < tasks.size(); j++) {
      t = max(t, (long long)j);
      if (freeQ.empty()) t = max(t, busyQ.top().first);
      while (!busyQ.empty() && busyQ.top().first <= t) {
        int i = busyQ.top().second;
        busyQ.pop();
        freeQ.push({servers[i], i});
      }
      int i = freeQ.top().second;
      freeQ.pop();
      ans[j] = i;
      busyQ.push({t + tasks[j], i});
    }
    return ans;
  }
};
