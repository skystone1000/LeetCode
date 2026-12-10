// =====================================================================================
// 1203. Sort Items by Groups Respecting Dependencies
// Difficulty: Hard
// Tags: Depth-First Search, Breadth-First Search, Graph Theory, Topological Sort,
// Directed Acyclic Graph
// URL: https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// =====================================================================================

// -------------------------------------------------------------------------------------
// Approach 1 of 2: DFS Topological Sort
// Time: O(n + m + E) Space: O(n + m + E)
// -------------------------------------------------------------------------------------
class Solution {
    int[] state;
    List<Integer> finished;

    public int[] sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        // an item with no group gets a group of its own
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m;
                m++;
            }
        }
        // edges point from the item before to the item after
        List<List<Integer>> itemNext = new ArrayList<>();
        for (int i = 0; i < n; i++) itemNext.add(new ArrayList<>());
        List<List<Integer>> groupNext = new ArrayList<>();
        for (int g = 0; g < m; g++) groupNext.add(new ArrayList<>());
        for (int i = 0; i < n; i++) {
            for (int before : beforeItems.get(i)) {
                itemNext.get(before).add(i);
                if (group[before] != group[i]) {
                    groupNext.get(group[before]).add(group[i]);
                }
            }
        }
        List<Integer> itemOrder = dfsSort(itemNext);
        List<Integer> groupOrder = dfsSort(groupNext);
        // a cycle means no order exists
        if (itemOrder == null || groupOrder == null) return new int[0];
        // items keep their sorted order inside each group
        List<List<Integer>> members = new ArrayList<>();
        for (int g = 0; g < m; g++) members.add(new ArrayList<>());
        for (int item : itemOrder) members.get(group[item]).add(item);
        int[] result = new int[n];
        int k = 0;
        for (int g : groupOrder) {
            for (int item : members.get(g)) {
                result[k] = item;
                k++;
            }
        }
        return result;
    }

    // state 0 = new, 1 = on the path, 2 = finished
    List<Integer> dfsSort(List<List<Integer>> next) {
        state = new int[next.size()];
        finished = new ArrayList<>();
        for (int v = 0; v < next.size(); v++) {
            if (state[v] == 0 && !visit(v, next)) return null;
        }
        // the last to finish comes first
        Collections.reverse(finished);
        return finished;
    }

    boolean visit(int v, List<List<Integer>> next) {
        state[v] = 1;
        for (int w : next.get(v)) {
            // w is still on the path: a cycle
            if (state[w] == 1) return false;
            if (state[w] == 0 && !visit(w, next)) return false;
        }
        state[v] = 2;
        finished.add(v);
        return true;
    }
}

// -------------------------------------------------------------------------------------
// Approach 2 of 2: Kahn's Two Sorts (optimal)
// Time: O(n + m + E) Space: O(n + m + E)
// -------------------------------------------------------------------------------------
class Solution {
    public int[] sortItems(int n, int m, int[] group, List<List<Integer>> beforeItems) {
        // an item with no group gets a group of its own
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m;
                m++;
            }
        }
        // edges point from the item before to the item after
        List<List<Integer>> itemNext = new ArrayList<>();
        for (int i = 0; i < n; i++) itemNext.add(new ArrayList<>());
        List<List<Integer>> groupNext = new ArrayList<>();
        for (int g = 0; g < m; g++) groupNext.add(new ArrayList<>());
        int[] itemIn = new int[n];
        int[] groupIn = new int[m];
        for (int i = 0; i < n; i++) {
            for (int before : beforeItems.get(i)) {
                itemNext.get(before).add(i);
                itemIn[i]++;
                if (group[before] != group[i]) {
                    groupNext.get(group[before]).add(group[i]);
                    groupIn[group[i]]++;
                }
            }
        }
        List<Integer> itemOrder = kahnSort(itemNext, itemIn);
        List<Integer> groupOrder = kahnSort(groupNext, groupIn);
        // a cycle leaves some node out of the order
        if (itemOrder.size() < n || groupOrder.size() < m) return new int[0];
        // items keep their sorted order inside each group
        List<List<Integer>> members = new ArrayList<>();
        for (int g = 0; g < m; g++) members.add(new ArrayList<>());
        for (int item : itemOrder) members.get(group[item]).add(item);
        int[] result = new int[n];
        int k = 0;
        for (int g : groupOrder) {
            for (int item : members.get(g)) {
                result[k] = item;
                k++;
            }
        }
        return result;
    }

    // take nodes once nothing is left before them
    List<Integer> kahnSort(List<List<Integer>> next, int[] inCount) {
        Deque<Integer> queue = new ArrayDeque<>();
        for (int v = 0; v < inCount.length; v++) {
            if (inCount[v] == 0) queue.add(v);
        }
        List<Integer> order = new ArrayList<>();
        while (!queue.isEmpty()) {
            int v = queue.poll();
            order.add(v);
            for (int w : next.get(v)) {
                inCount[w]--;
                if (inCount[w] == 0) queue.add(w);
            }
        }
        return order;
    }
}
