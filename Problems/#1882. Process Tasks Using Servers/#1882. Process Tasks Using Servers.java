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
    public int[] assignTasks(int[] servers, int[] tasks) {
        int n = servers.length;
        int m = tasks.length;
        // the second each server is free again
        long[] freeAt = new long[n];
        int[] ans = new int[m];
        long time = 0;
        for (int j = 0; j < m; j++) {
            // task j arrives at second j
            time = Math.max(time, j);
            // nobody free: wait for the first release
            long earliest = freeAt[0];
            for (int i = 1; i < n; i++) {
                earliest = Math.min(earliest, freeAt[i]);
            }
            time = Math.max(time, earliest);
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
}

// --------------------------------------------------------------------------
// Approach 2 of 2: Two Heaps (optimal)
// Time: O((n + m) log n) Space: O(n)
// --------------------------------------------------------------------------
class Solution {
    public int[] assignTasks(int[] servers, int[] tasks) {
        // compare pairs: first value, then index
        Comparator<long[]> byPair = (a, b) -> {
            if (a[0] != b[0]) return Long.compare(a[0], b[0]);
            return Long.compare(a[1], b[1]);
        };
        // free servers by (weight, index)
        PriorityQueue<long[]> freeServers = new PriorityQueue<>(byPair);
        // busy servers by (free time, index)
        PriorityQueue<long[]> busyServers = new PriorityQueue<>(byPair);
        int n = servers.length;
        int m = tasks.length;
        for (int i = 0; i < n; i++) {
            freeServers.add(new long[] {servers[i], i});
        }
        int[] ans = new int[m];
        long time = 0;
        for (int j = 0; j < m; j++) {
            // task j arrives at second j
            time = Math.max(time, j);
            // nobody free: jump to the next release
            if (freeServers.isEmpty()) {
                time = Math.max(time, busyServers.peek()[0]);
            }
            // release every server done by now
            while (!busyServers.isEmpty() && busyServers.peek()[0] <= time) {
                int i = (int) busyServers.poll()[1];
                freeServers.add(new long[] {servers[i], i});
            }
            // the lightest free server takes task j
            int i = (int) freeServers.poll()[1];
            ans[j] = i;
            busyServers.add(new long[] {time + tasks[j], i});
        }
        return ans;
    }
}
