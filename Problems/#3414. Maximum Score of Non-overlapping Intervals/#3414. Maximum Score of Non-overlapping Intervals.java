// ============================================================
// 3414. Maximum Score of Non-overlapping Intervals
// Difficulty : Hard
// Tags       : Array, Binary Search, Dynamic Programming, Sorting
// URL        : https://leetcode.com/problems/maximum-score-of-non-overlapping-intervals/
// ============================================================
import java.util.*;

class Solution {
    // table[i][k] = best score using the first i intervals of `order`
    // (order must already be sorted by end time), picking at most k.
    long[] scoreEnds;

    long[][] buildScoreTable(List<Integer> order, int[][] intervals) {
        order = new ArrayList<>(order);
        order.sort((a, b) -> intervals[a][1] - intervals[b][1]);
        int m = order.size();
        long[] ends = new long[m];
        for (int i = 0; i < m; i++) ends[i] = intervals[order.get(i)][1];

        long[][] table = new long[m + 1][5];
        for (int i = 1; i <= m; i++) {
            int cur = order.get(i - 1);
            int j = lowerBound(ends, 0, i - 1, intervals[cur][0]);
            table[i] = table[i - 1].clone();
            for (int k = 1; k <= 4; k++)
                table[i][k] = Math.max(table[i - 1][k], (long) intervals[cur][2] + table[j][k - 1]);
        }
        scoreEnds = ends;
        return table;
    }

    // Best score, from the table above, using items that end before `threshold`.
    long scoreBefore(long[] ends, long[][] table, long threshold, int k) {
        int pos = lowerBound(ends, 0, ends.length, threshold);
        return table[pos][k];
    }

    long[] suffixStarts;

    // Mirror of buildScoreTable, built from the right: `order` sorted by
    // start time, table[i][k] = best score using order[i:], at most k.
    long[][] buildSuffixTable(List<Integer> order, int[][] intervals) {
        order = new ArrayList<>(order);
        order.sort((a, b) -> intervals[a][0] - intervals[b][0]);
        int m = order.size();
        long[] starts = new long[m];
        for (int i = 0; i < m; i++) starts[i] = intervals[order.get(i)][0];

        long[][] table = new long[m + 1][5];
        for (int i = m - 1; i >= 0; i--) {
            int cur = order.get(i);
            int j = upperBound(starts, 0, m, intervals[cur][1]);
            table[i] = table[i + 1].clone();
            for (int k = 1; k <= 4; k++)
                table[i][k] = Math.max(table[i + 1][k], (long) intervals[cur][2] + table[j][k - 1]);
        }
        suffixStarts = starts;
        return table;
    }

    // Best score, from the table above, using items that start after `threshold`.
    long scoreAfter(long[] starts, long[][] table, long threshold, int k) {
        int pos = upperBound(starts, 0, starts.length, threshold);
        return table[pos][k];
    }

    static int lowerBound(long[] a, int from, int to, long key) {
        int lo = from, hi = to;
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (a[mid] < key) lo = mid + 1; else hi = mid;
        }
        return lo;
    }

    static int upperBound(long[] a, int from, int to, long key) {
        int lo = from, hi = to;
        while (lo < hi) {
            int mid = (lo + hi) >>> 1;
            if (a[mid] <= key) lo = mid + 1; else hi = mid;
        }
        return lo;
    }

    public int[] maximumWeight(int[][] intervals) {
        int n = intervals.length;

        // 1) The max score, using every interval sorted by end time.
        List<Integer> allIds = new ArrayList<>();
        for (int i = 0; i < n; i++) allIds.add(i);
        long[][] fullTable = buildScoreTable(allIds, intervals);
        long bestScore = fullTable[n][4];

        // 2) The score alone doesn't say WHICH intervals. Fix indices
        // smallest-first: at each remaining budget, rebuild both tables on
        // whatever is still compatible with what's already chosen, then take
        // the smallest index whose best completion still hits the target
        // score exactly.
        List<Integer> chosen = new ArrayList<>();
        List<int[]> takenBounds = new ArrayList<>(); // {start, end} already chosen
        boolean[] used = new boolean[n];
        int budget = 4;
        long total = 0;

        while (budget > 0) {
            List<Integer> free = new ArrayList<>();
            for (int i = 0; i < n; i++) {
                if (used[i]) continue;
                boolean blocked = false;
                for (int[] t : takenBounds)
                    if (!(intervals[i][1] < t[0] || t[1] < intervals[i][0])) blocked = true;
                if (!blocked) free.add(i);
            }
            if (free.isEmpty()) break;

            long[][] leftTable = buildScoreTable(free, intervals);
            long[] ends = scoreEnds;
            long[][] rightTable = buildSuffixTable(free, intervals);
            long[] starts = suffixStarts;
            long need = bestScore - total;

            List<Integer> sortedFree = new ArrayList<>(free);
            Collections.sort(sortedFree);
            int pick = -1;
            for (int i : sortedFree) {
                long bestSplit = Long.MIN_VALUE;
                for (int a = 0; a < budget; a++) {
                    long v = scoreBefore(ends, leftTable, intervals[i][0], a)
                        + scoreAfter(starts, rightTable, intervals[i][1], budget - 1 - a);
                    bestSplit = Math.max(bestSplit, v);
                }
                if (intervals[i][2] + bestSplit == need) { pick = i; break; }
            }
            if (pick < 0) break;

            chosen.add(pick);
            total += intervals[pick][2];
            takenBounds.add(new int[]{intervals[pick][0], intervals[pick][1]});
            used[pick] = true;
            budget--;
        }

        Collections.sort(chosen);
        int[] res = new int[chosen.size()];
        for (int i = 0; i < res.length; i++) res[i] = chosen.get(i);
        return res;
    }
}
