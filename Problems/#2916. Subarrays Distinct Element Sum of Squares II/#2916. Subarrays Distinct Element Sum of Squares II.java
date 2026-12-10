// ===================================================================
// 2916. Subarrays Distinct Element Sum of Squares II
// Difficulty: Hard
// Tags: Array, Hash Table, Binary Indexed Tree, Segment Tree
// URL:
// https://leetcode.com/problems/subarrays-distinct-element-sum-of-squares-ii/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===================================================================

// -------------------------------------------------------------------
// Approach 1 of 3: Grow From Each Start
// Time: O(n²) Space: O(n)
// -------------------------------------------------------------------
class Solution {
    public int sumCounts(int[] nums) {
        final long MOD = 1_000_000_007L;
        int n = nums.length;
        long total = 0;
        // every start i
        for (int i = 0; i < n; i++) {
            Set<Integer> seen = new HashSet<>();
            // grow the end j to the right
            for (int j = i; j < n; j++) {
                seen.add(nums[j]);
                long d = seen.size();
                total = (total + d * d) % MOD;
            }
        }
        return (int) total;
    }
}

// -------------------------------------------------------------------
// Approach 2 of 3: Sweep the End, Bump Every Start
// Time: O(n²) Space: O(n)
// -------------------------------------------------------------------
class Solution {
    public int sumCounts(int[] nums) {
        final long MOD = 1_000_000_007L;
        int n = nums.length;
        // f[i] = distinct count of nums[i..j]
        long[] f = new long[n];
        int[] last = new int[100001];
        Arrays.fill(last, -1);
        long sq = 0, ans = 0;
        for (int j = 0; j < n; j++) {
            int p = last[nums[j]];
            last[nums[j]] = j;
            // starts after p gain nums[j]
            for (int i = p + 1; i <= j; i++) {
                // (f+1)^2 - f^2 = 2f + 1
                sq += 2 * f[i] + 1;
                f[i]++;
            }
            // sq sums every start
            ans = (ans + sq) % MOD;
        }
        return (int) ans;
    }
}

// -------------------------------------------------------------------
// Approach 3 of 3: Sweep + Segment Tree (optimal)
// Time: O(n log n) Space: O(n)
// -------------------------------------------------------------------
class Solution {
    // sum[x]: f over node x's range, minus
    // the bumps its ancestors still hold
    private long[] sum, tag;

    // add one to f[l..r]; return the old sum
    private long bump(int x, int a, int b, int l, int r, long above) {
        if (r < a || b < l) return 0;
        long k = Math.min(b, r) - Math.max(a, l) + 1, old;
        if (l <= a && b <= r) {
            // fully covered: tag it, stop here
            old = sum[x] + above * k;
            tag[x]++;
        } else {
            int m = (a + b) / 2;
            long down = above + tag[x];
            old = bump(2 * x, a, m, l, r, down);
            old += bump(2 * x + 1, m + 1, b, l, r, down);
        }
        sum[x] += k;
        return old;
    }

    public int sumCounts(int[] nums) {
        final long MOD = 1_000_000_007L;
        int n = nums.length;
        sum = new long[4 * n];
        tag = new long[4 * n];
        int[] last = new int[100001];
        Arrays.fill(last, -1);
        long sq = 0, ans = 0;
        for (int j = 0; j < n; j++) {
            int p = last[nums[j]];
            last[nums[j]] = j;
            // starts p+1..j gain one: +2f+1 each
            long old = bump(1, 0, n - 1, p + 1, j, 0);
            sq = (sq + 2 * old + j - p) % MOD;
            ans = (ans + sq) % MOD;
        }
        return (int) ans;
    }
}
