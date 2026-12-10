class Solution {
    public int largestOverlap(int[][] img1, int[][] img2) {
        int n = img1.length, best = 0;

        // Where the ones are. Everything else in the grid is irrelevant.
        List<int[]> a = new ArrayList<>(), b = new ArrayList<>();
        for (int r = 0; r < n; r++)
            for (int c = 0; c < n; c++) {
                if (img1[r][c] == 1) a.add(new int[]{r, c});
                if (img2[r][c] == 1) b.add(new int[]{r, c});
            }

        // One tally slot per shift. Offsets run from -(n-1) to n-1, so add n
        // to index them from zero.
        int[][] votes = new int[2 * n][2 * n];

        // Every pair of ones agrees on exactly one shift. Let it vote.
        for (int[] p : a)
            for (int[] q : b)
                best = Math.max(best, ++votes[q[0] - p[0] + n][q[1] - p[1] + n]);

        return best;
    }
}
