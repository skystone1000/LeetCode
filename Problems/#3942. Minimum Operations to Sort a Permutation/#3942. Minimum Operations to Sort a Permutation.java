// =======================================================================
// 3942. Minimum Operations to Sort a Permutation
// Difficulty: Medium
// Tags: Array, Math, Breadth-First Search
// URL:
// https://leetcode.com/problems/minimum-operations-to-sort-a-permutation/
// 3 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =======================================================================

// -----------------------------------------------------------------------
// Approach 1 of 3: BFS Over Whole Arrays
// Time: O(n²) Space: O(n²)
// -----------------------------------------------------------------------
class Solution {
    public int minOperations(int[] nums) {
        int n = nums.length;
        List<Integer> start = new ArrayList<>();
        for (int x : nums) start.add(x);
        List<Integer> target = new ArrayList<>();
        for (int x = 0; x < n; x++) target.add(x);
        // breadth-first over whole arrays
        Map<List<Integer>, Integer> dist = new HashMap<>();
        dist.put(start, 0);
        Deque<List<Integer>> queue = new ArrayDeque<>();
        queue.add(start);
        while (!queue.isEmpty()) {
            List<Integer> a = queue.poll();
            if (a.equals(target)) return dist.get(a);
            // reverse it, or rotate it left by one
            List<Integer> r = new ArrayList<>(a);
            Collections.reverse(r);
            List<Integer> l = new ArrayList<>(a);
            Collections.rotate(l, -1);
            for (List<Integer> b : List.of(r, l)) {
                if (!dist.containsKey(b)) {
                    dist.put(b, dist.get(a) + 1);
                    queue.add(b);
                }
            }
        }
        // no reachable array is sorted
        return -1;
    }
}

// -----------------------------------------------------------------------
// Approach 2 of 3: BFS Over Two-Number States
// Time: O(n) Space: O(n)
// -----------------------------------------------------------------------
class Solution {
    public int minOperations(int[] nums) {
        int n = nums.length;
        boolean up = true, down = true;
        // climbs by one, or falls by one, wrapping
        for (int j = 0; j < n; j++) {
            int d = (nums[(j + 1) % n] - nums[j] + n) % n;
            if (d != 1 % n) up = false;
            if (d != n - 1) down = false;
        }
        // state: (flipped, left rotations)
        int[][] dist = new int[2][n];
        for (int[] row : dist) Arrays.fill(row, -1);
        dist[0][0] = 0;
        Deque<int[]> queue = new ArrayDeque<>();
        queue.add(new int[] {0, 0});
        while (!queue.isEmpty()) {
            int[] cur = queue.poll();
            int f = cur[0], s = cur[1];
            int first = f == 1 ? nums[n - 1 - s] : nums[s];
            // sorted: it starts at 0 and climbs
            if (first == 0 && (f == 1 ? down : up)) return dist[f][s];
            // reverse, or rotate left by one
            int[][] next = {{1 - f, (n - s) % n}, {f, (s + 1) % n}};
            for (int[] nx : next) {
                if (dist[nx[0]][nx[1]] < 0) {
                    dist[nx[0]][nx[1]] = dist[f][s] + 1;
                    queue.add(nx);
                }
            }
        }
        return -1;
    }
}

// -----------------------------------------------------------------------
// Approach 3 of 3: Count by Case (optimal)
// Time: O(n) Space: O(1)
// -----------------------------------------------------------------------
class Solution {
    public int minOperations(int[] nums) {
        int n = nums.length, i = 0;
        boolean up = true, down = true;
        // climbs by one, or falls by one, wrapping
        for (int j = 0; j < n; j++) {
            if (nums[j] == 0) i = j;
            int d = (nums[(j + 1) % n] - nums[j] + n) % n;
            if (d != 1 % n) up = false;
            if (d != n - 1) down = false;
        }
        int best = Integer.MAX_VALUE;
        // rotate i times, or reverse, rotate, reverse
        if (up) best = Math.min(i, (n - i) % n + 2);
        // reverse then rotate, or rotate then reverse
        if (down) best = Math.min(best, Math.min(n - i, (i + 1) % n + 1));
        return best == Integer.MAX_VALUE ? -1 : best;
    }
}
