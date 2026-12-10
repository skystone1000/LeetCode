// ============================================================
// 3525. Find X Value of Array II
// Difficulty : Hard
// Tags       : Array, Math, Segment Tree
// URL        : https://leetcode.com/problems/find-x-value-of-array-ii/
// ============================================================
class Solution {
    private int K, size;
    private int[] prod;
    private int[][] cnt;

    public int[] resultArray(int[] nums, int k, int[][] queries) {
        int n = nums.length;
        K = k;
        size = 1;
        while (size < n) size <<= 1;
        // Each node summarises one segment of the array:
        //   prod[i]   the product of the whole segment, mod k
        //   cnt[i][x] how many of its NON-EMPTY PREFIXES leave remainder x
        // Padding leaves keep prod 1 and an all-zero tally, so they are a true
        // identity for the merge: no product of their own, and no prefix.
        prod = new int[2 * size];
        cnt = new int[2 * size][k];
        Arrays.fill(prod, 1);
        for (int i = 0; i < n; i++) {
            int r = nums[i] % k;
            prod[size + i] = r;
            cnt[size + i][r] = 1;
        }
        for (int i = size - 1; i > 0; i--) pull(i);

        int[] res = new int[queries.length];
        for (int qi = 0; qi < queries.length; qi++) {
            int idx = queries[qi][0], val = queries[qi][1];
            int start = queries[qi][2], x = queries[qi][3];
            int i = size + idx;                 // the update persists
            Arrays.fill(cnt[i], 0);
            prod[i] = val % K;
            cnt[i][prod[i]] = 1;
            for (i >>= 1; i > 0; i >>= 1) pull(i);
            res[qi] = fold(start)[x];
        }
        return res;
    }

    // A prefix of a merged range is either a prefix of the left half, or the
    // whole left half followed by a prefix of the right half — which is why the
    // right child's tally shifts by the left child's product.
    private void pull(int i) {
        int l = 2 * i, r = 2 * i + 1;
        prod[i] = prod[l] * prod[r] % K;
        int[] c = cnt[i];
        for (int x = 0; x < K; x++) c[x] = cnt[l][x];
        for (int x = 0; x < K; x++)
            if (cnt[r][x] != 0) c[prod[l] * x % K] += cnt[r][x];
    }

    // Fold the covering nodes LEFT TO RIGHT. The merge is associative but NOT
    // commutative, so the order they combine in is the answer.
    private int[] fold(int start) {
        int[] acc = new int[K];
        int p = 1;
        int l = size + start, hi = 2 * size;
        while (l < hi) {
            if ((l & 1) != 0) {
                for (int t = 0; t < K; t++)
                    if (cnt[l][t] != 0) acc[p * t % K] += cnt[l][t];
                p = p * prod[l] % K;
                l++;
            }
            l >>= 1;
            hi >>= 1;
        }
        return acc;
    }
}
