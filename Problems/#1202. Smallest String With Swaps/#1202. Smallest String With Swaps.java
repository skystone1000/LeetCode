// =============================================================================
// 1202. Smallest String With Swaps
// Difficulty: Medium
// Tags: Array, Hash Table, String, Depth-First Search, Breadth-First Search,
// Union-Find, Sorting
// URL: https://leetcode.com/problems/smallest-string-with-swaps/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// =============================================================================

// -----------------------------------------------------------------------------
// Approach 1 of 2: DFS Components
// Time: O(n log n + m) Space: O(n + m)
// -----------------------------------------------------------------------------
class Solution {
    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();
        List<List<Integer>> graph = new ArrayList<>();
        for (int i = 0; i < n; i++) graph.add(new ArrayList<>());
        for (List<Integer> p : pairs) {
            graph.get(p.get(0)).add(p.get(1));
            graph.get(p.get(1)).add(p.get(0));
        }
        boolean[] seen = new boolean[n];
        char[] result = new char[n];
        for (int start = 0; start < n; start++) {
            if (seen[start]) continue;
            // collect every index linked to start
            seen[start] = true;
            Deque<Integer> stack = new ArrayDeque<>();
            stack.push(start);
            List<Integer> group = new ArrayList<>();
            while (!stack.isEmpty()) {
                int i = stack.pop();
                group.add(i);
                for (int j : graph.get(i)) {
                    if (!seen[j]) {
                        seen[j] = true;
                        stack.push(j);
                    }
                }
            }
            // smallest letters go to smallest indices
            Collections.sort(group);
            char[] letters = new char[group.size()];
            for (int k = 0; k < group.size(); k++) {
                letters[k] = s.charAt(group.get(k));
            }
            Arrays.sort(letters);
            for (int k = 0; k < group.size(); k++) {
                result[group.get(k)] = letters[k];
            }
        }
        return new String(result);
    }
}

// -----------------------------------------------------------------------------
// Approach 2 of 2: Union-Find (optimal)
// Time: O((n + m) log n) Space: O(n)
// -----------------------------------------------------------------------------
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

    public String smallestStringWithSwaps(String s, List<List<Integer>> pairs) {
        int n = s.length();
        parent = new int[n];
        for (int i = 0; i < n; i++) parent[i] = i;
        // join the groups of every pair
        for (List<Integer> p : pairs) {
            parent[find(p.get(1))] = find(p.get(0));
        }
        // collect each group's letters
        StringBuilder[] groups = new StringBuilder[n];
        for (int i = 0; i < n; i++) groups[i] = new StringBuilder();
        for (int i = 0; i < n; i++) groups[find(i)].append(s.charAt(i));
        char[][] letters = new char[n][];
        for (int i = 0; i < n; i++) {
            letters[i] = groups[i].toString().toCharArray();
            Arrays.sort(letters[i]);
        }
        // each group hands out its letters in order
        int[] used = new int[n];
        char[] result = new char[n];
        for (int i = 0; i < n; i++) {
            int leader = find(i);
            result[i] = letters[leader][used[leader]];
            used[leader]++;
        }
        return new String(result);
    }
}
