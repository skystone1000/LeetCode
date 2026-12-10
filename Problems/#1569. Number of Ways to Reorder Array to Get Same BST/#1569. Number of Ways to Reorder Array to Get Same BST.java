// =============================================================================
// 1569. Number of Ways to Reorder Array to Get Same BST
// Difficulty: Hard
// Tags: Binary Search Tree, Combinatorics, Divide and Conquer, Dynamic
// Programming, Math, Array, Tree, Binary Tree, Memoization, Union-Find,
// Fermat's Little Theorem
// URL:
// https://leetcode.com/problems/number-of-ways-to-reorder-array-to-get-same-bst/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// =============================================================================

// -----------------------------------------------------------------------------
// Approach 1 of 2: Try Every Order
// Time: O(n! · n²) Space: O(n)
// -----------------------------------------------------------------------------
class Solution {
    public int numOfWays(int[] nums) {
        int[] target = shape(nums);
        int[] p = nums.clone();
        Arrays.sort(p);
        long count = 0;
        // try every order of the values
        do {
            if (Arrays.equals(shape(p), target)) count++;
        } while (nextPermutation(p));
        // the original order is not a reorder
        return (int) ((count - 1) % 1_000_000_007L);
    }

    // parent[v]: the node v hangs from
    private int[] shape(int[] a) {
        int n = a.length;
        int[] parent = new int[n + 1], lc = new int[n + 1], rc = new int[n + 1];
        for (int i = 1; i < n; i++) {
            int cur = a[0];
            // walk down to an empty slot
            while (true) {
                int[] side = a[i] < cur ? lc : rc;
                if (side[cur] == 0) {
                    side[cur] = a[i];
                    parent[a[i]] = cur;
                    break;
                }
                cur = side[cur];
            }
        }
        return parent;
    }

    // the next order in sorted sequence, or false
    private boolean nextPermutation(int[] p) {
        int i = p.length - 2;
        while (i >= 0 && p[i] >= p[i + 1]) i--;
        if (i < 0) return false;
        int j = p.length - 1;
        while (p[j] <= p[i]) j--;
        swap(p, i, j);
        for (int l = i + 1, r = p.length - 1; l < r; l++, r--) swap(p, l, r);
        return true;
    }

    private void swap(int[] p, int i, int j) {
        int t = p[i];
        p[i] = p[j];
        p[j] = t;
    }
}

// -----------------------------------------------------------------------------
// Approach 2 of 2: Interleave the Two Halves (optimal)
// Time: O(n²) Space: O(n²)
// -----------------------------------------------------------------------------
class Solution {
    private static final long MOD = 1_000_000_007L;
    private long[][] C;

    public int numOfWays(int[] nums) {
        int n = nums.length;
        // Pascal's triangle: C[i][j] is i choose j
        C = new long[n + 1][n + 1];
        for (int i = 0; i <= n; i++) {
            C[i][0] = 1;
            for (int j = 1; j <= i; j++)
                C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
        List<Integer> all = new ArrayList<>();
        for (int x : nums) all.add(x);
        // every order counted, minus the original
        return (int) ((ways(all) - 1 + MOD) % MOD);
    }

    private long ways(List<Integer> a) {
        if (a.size() <= 2) return 1;
        // the root splits the rest in two
        List<Integer> left = new ArrayList<>(), right = new ArrayList<>();
        for (int i = 1; i < a.size(); i++) {
            if (a.get(i) < a.get(0)) left.add(a.get(i));
            else right.add(a.get(i));
        }
        // pick the left half's seats, then order each half
        long r = C[a.size() - 1][left.size()];
        r = r * ways(left) % MOD;
        return r * ways(right) % MOD;
    }
}
