// ============================================================
// 3629. Minimum Jumps to Reach End via Prime Teleportation
// Difficulty : Medium
// Tags       : Array, BFS, Math, Number Theory, Sieve of Eratosthenes
// URL        : https://leetcode.com/problems/minimum-jumps-to-reach-end-via-prime-teleportation/
// ============================================================
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minJumps(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return 0;

        // Map each prime factor -> indices of elements divisible by it
        unordered_map<int, vector<int>> primeMap;
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            for (int d = 2; (long long)d * d <= x; d++) {
                if (x % d == 0) {
                    primeMap[d].push_back(i);
                    while (x % d == 0) x /= d;
                }
            }
            if (x > 1) primeMap[x].push_back(i);
        }

        // BFS
        vector<bool> visited(n, false);
        visited[0] = true;
        queue<int> q;
        q.push(0);
        int jumps = 0;

        while (!q.empty()) {
            jumps++;
            int sz = q.size();
            while (sz--) {
                int i = q.front(); q.pop();

                // Adjacent
                for (int ni : {i - 1, i + 1}) {
                    if (ni >= 0 && ni < n && !visited[ni]) {
                        if (ni == n - 1) return jumps;
                        visited[ni] = true;
                        q.push(ni);
                    }
                }

                // Prime teleportation
                int x = nums[i];
                vector<int> factors;
                for (int d = 2; (long long)d * d <= x; d++) {
                    if (x % d == 0) {
                        factors.push_back(d);
                        while (x % d == 0) x /= d;
                    }
                }
                if (x > 1) factors.push_back(x);

                for (int p : factors) {
                    if (primeMap.count(p)) {
                        for (int j : primeMap[p]) {
                            if (!visited[j]) {
                                if (j == n - 1) return jumps;
                                visited[j] = true;
                                q.push(j);
                            }
                        }
                        primeMap.erase(p); // prevent re-visiting same prime group
                    }
                }
            }
        }
        return -1;
    }
};
