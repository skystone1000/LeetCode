// ==========================================================================================
// 1606. Find Servers That Handled Most Number of Requests
// Difficulty: Hard
// Tags: Array, Heap (Priority Queue), Simulation, Ordered Set
// URL: https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// ==========================================================================================

// ------------------------------------------------------------------------------------------
// Approach 1 of 2: Scan from i % k
// Time: O(n · k) Space: O(k)
// ------------------------------------------------------------------------------------------
class Solution {
    public List<Integer> busiestServers(int k, int[] arrival, int[] load) {
        // the time each server is free again
        long[] freeAt = new long[k];
        int[] handled = new int[k];
        for (int i = 0; i < arrival.length; i++) {
            // try i % k first, then the next ones
            for (int step = 0; step < k; step++) {
                int server = (i + step) % k;
                if (freeAt[server] <= arrival[i]) {
                    freeAt[server] = (long) arrival[i] + load[i];
                    handled[server]++;
                    break;
                }
            }
        }
        // every server tied for the most
        int most = 0;
        for (int count : handled) {
            most = Math.max(most, count);
        }
        List<Integer> busiest = new ArrayList<>();
        for (int server = 0; server < k; server++) {
            if (handled[server] == most) {
                busiest.add(server);
            }
        }
        return busiest;
    }
}

// ------------------------------------------------------------------------------------------
// Approach 2 of 2: Ordered Set + Heap (optimal)
// Time: O(n log k) Space: O(k)
// ------------------------------------------------------------------------------------------
class Solution {
    public List<Integer> busiestServers(int k, int[] arrival, int[] load) {
        // free servers, kept sorted by id
        TreeSet<Integer> freeServers = new TreeSet<>();
        for (int server = 0; server < k; server++) {
            freeServers.add(server);
        }
        // busy servers by (end time, id)
        PriorityQueue<long[]> busy = new PriorityQueue<>((a, b) -> Long.compare(a[0], b[0]));
        int[] handled = new int[k];
        for (int i = 0; i < arrival.length; i++) {
            long now = arrival[i];
            // release every server done by now
            while (!busy.isEmpty() && busy.peek()[0] <= now) {
                freeServers.add((int) busy.poll()[1]);
            }
            // all busy: drop the request
            if (freeServers.isEmpty()) continue;
            // first free id at or after i % k
            Integer server = freeServers.ceiling(i % k);
            // none after it: wrap to the smallest
            if (server == null) {
                server = freeServers.first();
            }
            freeServers.remove(server);
            handled[server]++;
            busy.add(new long[] {now + load[i], server});
        }
        // every server tied for the most
        int most = 0;
        for (int count : handled) {
            most = Math.max(most, count);
        }
        List<Integer> busiest = new ArrayList<>();
        for (int server = 0; server < k; server++) {
            if (handled[server] == most) {
                busiest.add(server);
            }
        }
        return busiest;
    }
}
