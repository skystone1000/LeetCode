// =============================================================================
// 1606. Find Servers That Handled Most Number of Requests
// Difficulty: Hard
// Tags: Array, Heap (Priority Queue), Simulation, Ordered Set
// URL:
// https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// =============================================================================

// -----------------------------------------------------------------------------
// Approach 1 of 2: Scan from i % k
// Time: O(n · k) Space: O(k)
// -----------------------------------------------------------------------------
class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        // the time each server is free again
        vector<long long> freeAt(k, 0);
        vector<int> handled(k, 0);
        for (int i = 0; i < arrival.size(); i++) {
            // try i % k first, then the next ones
            for (int step = 0; step < k; step++) {
                int server = (i + step) % k;
                if (freeAt[server] <= arrival[i]) {
                    freeAt[server] = (long long)arrival[i] + load[i];
                    handled[server]++;
                    break;
                }
            }
        }
        // every server tied for the most
        int most = *max_element(handled.begin(), handled.end());
        vector<int> busiest;
        for (int server = 0; server < k; server++) {
            if (handled[server] == most) {
                busiest.push_back(server);
            }
        }
        return busiest;
    }
};

// -----------------------------------------------------------------------------
// Approach 2 of 2: Ordered Set + Heap (optimal)
// Time: O(n log k) Space: O(k)
// -----------------------------------------------------------------------------
class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        // free servers, kept sorted by id
        set<int> freeServers;
        for (int server = 0; server < k; server++) {
            freeServers.insert(server);
        }
        // busy servers by (end time, id)
        using Item = pair<long long, int>;
        priority_queue<Item, vector<Item>, greater<Item>> busy;
        vector<int> handled(k, 0);
        for (int i = 0; i < arrival.size(); i++) {
            long long now = arrival[i];
            // release every server done by now
            while (!busy.empty() && busy.top().first <= now) {
                freeServers.insert(busy.top().second);
                busy.pop();
            }
            // all busy: drop the request
            if (freeServers.empty()) continue;
            // first free id at or after i % k
            auto it = freeServers.lower_bound(i % k);
            // none after it: wrap to the smallest
            if (it == freeServers.end()) {
                it = freeServers.begin();
            }
            int server = *it;
            freeServers.erase(it);
            handled[server]++;
            busy.push({now + load[i], server});
        }
        // every server tied for the most
        int most = *max_element(handled.begin(), handled.end());
        vector<int> busiest;
        for (int server = 0; server < k; server++) {
            if (handled[server] == most) {
                busiest.push_back(server);
            }
        }
        return busiest;
    }
};

// -----------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------------------------------
class Solution {
public:
  vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
    set<int> freeS;
    for (int s = 0; s < k; s++) freeS.insert(s);
    using Item = pair<long long, int>;
    priority_queue<Item, vector<Item>, greater<Item>> busy;
    vector<int> cnt(k, 0);
    for (int i = 0; i < arrival.size(); i++) {
      while (!busy.empty() && busy.top().first <= arrival[i]) {
        freeS.insert(busy.top().second);
        busy.pop();
      }
      if (freeS.empty()) continue;
      auto it = freeS.lower_bound(i % k);
      if (it == freeS.end()) it = freeS.begin();
      int s = *it;
      freeS.erase(it);
      cnt[s]++;
      busy.push({(long long)arrival[i] + load[i], s});
    }
    int most = *max_element(cnt.begin(), cnt.end());
    vector<int> ans;
    for (int s = 0; s < k; s++) if (cnt[s] == most) ans.push_back(s);
    return ans;
  }
};
