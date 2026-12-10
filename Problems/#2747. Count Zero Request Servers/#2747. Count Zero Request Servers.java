// =======================================================================
// 2747. Count Zero Request Servers
// Difficulty: Medium
// Tags: Array, Hash Table, Sliding Window, Sorting
// URL: https://leetcode.com/problems/count-zero-request-servers/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =======================================================================

// -----------------------------------------------------------------------
// Approach 1 of 2: Scan Every Log
// Time: O(Q · (n + L)) Space: O(n)
// -----------------------------------------------------------------------
class Solution {
    public int[] countServers(int n, int[][] logs, int x, int[] queries) {
        int[] ans = new int[queries.length];
        for (int i = 0; i < queries.length; i++) {
            int q = queries[i];
            // mark servers with a request from q - x to q
            boolean[] busy = new boolean[n + 1];
            int active = 0;
            for (int[] log : logs) {
                int server = log[0];
                int time = log[1];
                if (time >= q - x && time <= q && !busy[server]) {
                    busy[server] = true;
                    active++;
                }
            }
            // everyone else got nothing
            ans[i] = n - active;
        }
        return ans;
    }
}

// -----------------------------------------------------------------------
// Approach 2 of 2: Sort, Then Slide a Window (optimal)
// Time: O(L log L + Q log Q) Space: O(n + Q)
// -----------------------------------------------------------------------
class Solution {
    public int[] countServers(int n, int[][] logs, int x, int[] queries) {
        // sort the logs by time
        Arrays.sort(logs, (a, b) -> a[1] - b[1]);
        // answer the queries from earliest to latest
        int m = queries.length;
        Integer[] order = new Integer[m];
        for (int i = 0; i < m; i++) order[i] = i;
        Arrays.sort(order, (a, b) -> queries[a] - queries[b]);
        int[] count = new int[n + 1];
        int[] ans = new int[m];
        int active = 0;
        int left = 0;
        int right = 0;
        for (int i : order) {
            int q = queries[i];
            // add every log up to time q
            while (right < logs.length && logs[right][1] <= q) {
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
}
