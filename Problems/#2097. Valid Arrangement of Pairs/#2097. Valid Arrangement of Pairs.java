// ================================================================================
// 2097. Valid Arrangement of Pairs
// Difficulty: Hard
// Tags: Array, Depth-First Search, Graph Theory, Eulerian Circuit, Eulerian Path,
// Semi-Eulerian Graph
// URL: https://leetcode.com/problems/valid-arrangement-of-pairs/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ================================================================================

// --------------------------------------------------------------------------------
// Approach 1 of 2: Backtracking
// Time: O(n!) Space: O(n)
// --------------------------------------------------------------------------------
class Solution {
    boolean[] used;
    List<int[]> result = new ArrayList<>();

    public int[][] validArrangement(int[][] pairs) {
        used = new boolean[pairs.length];
        extend(pairs, -1);
        return result.toArray(new int[0][]);
    }

    // add pairs one by one; undo on a dead end
    boolean extend(int[][] pairs, int end) {
        if (result.size() == pairs.length) return true;
        for (int i = 0; i < pairs.length; i++) {
            if (used[i]) continue;
            if (end != -1 && pairs[i][0] != end) continue;
            used[i] = true;
            result.add(pairs[i]);
            if (extend(pairs, pairs[i][1])) return true;
            used[i] = false;
            result.remove(result.size() - 1);
        }
        return false;
    }
}

// --------------------------------------------------------------------------------
// Approach 2 of 2: Hierholzer's Walk (optimal)
// Time: O(n) Space: O(n)
// --------------------------------------------------------------------------------
class Solution {
    public int[][] validArrangement(int[][] pairs) {
        // each pair is an arrow from start to end
        Map<Integer, List<Integer>> outEdges = new HashMap<>();
        Map<Integer, Integer> balance = new HashMap<>();
        for (int[] p : pairs) {
            if (!outEdges.containsKey(p[0])) outEdges.put(p[0], new ArrayList<>());
            outEdges.get(p[0]).add(p[1]);
            balance.put(p[0], balance.getOrDefault(p[0], 0) + 1);
            balance.put(p[1], balance.getOrDefault(p[1], 0) - 1);
        }
        // start where out is one more than in
        int start = pairs[0][0];
        for (int node : balance.keySet()) {
            if (balance.get(node) == 1) {
                start = node;
                break;
            }
        }
        // follow unused arrows; a stuck node joins the path
        Deque<Integer> stack = new ArrayDeque<>();
        stack.push(start);
        List<Integer> path = new ArrayList<>();
        while (!stack.isEmpty()) {
            int node = stack.peek();
            List<Integer> next = outEdges.get(node);
            if (next != null && !next.isEmpty()) {
                stack.push(next.remove(next.size() - 1));
            } else {
                path.add(stack.pop());
            }
        }
        Collections.reverse(path);
        // neighbours on the path form the pairs
        int[][] result = new int[path.size() - 1][2];
        for (int i = 0; i + 1 < path.size(); i++) {
            result[i][0] = path.get(i);
            result[i][1] = path.get(i + 1);
        }
        return result;
    }
}
