// ============================================================
// 3629. Minimum Jumps to Reach End via Prime Teleportation
// Difficulty : Medium
// Tags       : Array, BFS, Math, Number Theory, Sieve of Eratosthenes
// URL        : https://leetcode.com/problems/minimum-jumps-to-reach-end-via-prime-teleportation/
// ============================================================
import java.util.*;

class Solution {
    public int minJumps(int[] nums) {
        int n = nums.length;
        if (n == 1) return 0;

        // Map prime factor -> list of indices
        Map<Integer, List<Integer>> primeMap = new HashMap<>();
        for (int i = 0; i < n; i++) {
            int x = nums[i];
            for (int d = 2; (long) d * d <= x; d++) {
                if (x % d == 0) {
                    primeMap.computeIfAbsent(d, k -> new ArrayList<>()).add(i);
                    while (x % d == 0) x /= d;
                }
            }
            if (x > 1) primeMap.computeIfAbsent(x, k -> new ArrayList<>()).add(i);
        }

        boolean[] visited = new boolean[n];
        visited[0] = true;
        Queue<Integer> queue = new LinkedList<>();
        queue.add(0);
        int jumps = 0;

        while (!queue.isEmpty()) {
            jumps++;
            int sz = queue.size();
            while (sz-- > 0) {
                int i = queue.poll();

                // Adjacent
                for (int ni : new int[]{i - 1, i + 1}) {
                    if (ni >= 0 && ni < n && !visited[ni]) {
                        if (ni == n - 1) return jumps;
                        visited[ni] = true;
                        queue.add(ni);
                    }
                }

                // Prime teleportation
                int x = nums[i];
                List<Integer> factors = new ArrayList<>();
                for (int d = 2; (long) d * d <= x; d++) {
                    if (x % d == 0) {
                        factors.add(d);
                        while (x % d == 0) x /= d;
                    }
                }
                if (x > 1) factors.add(x);

                for (int p : factors) {
                    List<Integer> peers = primeMap.remove(p);
                    if (peers != null) {
                        for (int j : peers) {
                            if (!visited[j]) {
                                if (j == n - 1) return jumps;
                                visited[j] = true;
                                queue.add(j);
                            }
                        }
                    }
                }
            }
        }
        return -1;
    }
}
