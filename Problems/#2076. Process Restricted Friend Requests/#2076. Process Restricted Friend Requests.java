// ================================================================
// 2076. Process Restricted Friend Requests
// Difficulty: Hard
// Tags: Union-Find, Graph Theory
// URL:
// https://leetcode.com/problems/process-restricted-friend-requests/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ================================================================

// ----------------------------------------------------------------
// Approach 1 of 2: Search Both Groups
// Time: O(q·(n + q + r)) Space: O(n + q)
// ----------------------------------------------------------------
class Solution {
    List<List<Integer>> friends = new ArrayList<>();

    // mark everyone reachable from start
    boolean[] group(int start, int n) {
        boolean[] seen = new boolean[n];
        seen[start] = true;
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(start);
        while (!stack.isEmpty()) {
            int person = stack.pop();
            for (int other : friends.get(person)) {
                if (!seen[other]) {
                    seen[other] = true;
                    stack.push(other);
                }
            }
        }
        return seen;
    }

    public boolean[] friendRequests(int n, int[][] restrictions,
                                    int[][] requests) {
        for (int i = 0; i < n; i++) friends.add(new ArrayList<>());
        boolean[] result = new boolean[requests.length];
        for (int j = 0; j < requests.length; j++) {
            int u = requests[j][0], v = requests[j][1];
            boolean[] inU = group(u, n);
            boolean[] inV = group(v, n);
            boolean ok = true;
            for (int[] r : restrictions) {
                int x = r[0], y = r[1];
                // x and y would end up in one group
                if ((inU[x] && inV[y]) || (inU[y] && inV[x])) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                friends.get(u).add(v);
                friends.get(v).add(u);
            }
            result[j] = ok;
        }
        return result;
    }
}

// ----------------------------------------------------------------
// Approach 2 of 2: Union-Find (optimal)
// Time: O(q·r·log n) Space: O(n)
// ----------------------------------------------------------------
class Solution {
    int[] parent;

    // follow parents up to the group's leader
    int find(int x) {
        while (parent[x] != x) {
            // point x at its grandparent
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    public boolean[] friendRequests(int n, int[][] restrictions,
                                    int[][] requests) {
        parent = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;
        boolean[] result = new boolean[requests.length];
        for (int j = 0; j < requests.length; j++) {
            int a = find(requests[j][0]);
            int b = find(requests[j][1]);
            boolean ok = true;
            for (int[] r : restrictions) {
                int rx = find(r[0]);
                int ry = find(r[1]);
                // this pair would join the two groups
                if ((rx == a && ry == b) || (rx == b && ry == a)) {
                    ok = false;
                    break;
                }
            }
            if (ok) parent[b] = a;
            result[j] = ok;
        }
        return result;
    }
}
