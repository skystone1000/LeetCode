// ============================================================
// 3414. Maximum Score of Non-overlapping Intervals
// Difficulty : Hard
// Tags       : Array, Binary Search, Dynamic Programming, Sorting
// URL        : https://leetcode.com/problems/maximum-score-of-non-overlapping-intervals/
// ============================================================
class Solution {
public:
    // table[i][k] = best score using the first i intervals of `order`
    // (order must already be sorted by end time), picking at most k.
    pair<vector<long long>, vector<array<long long, 5>>>
    buildScoreTable(vector<int> order, vector<vector<int>>& iv) {
        sort(order.begin(), order.end(),
             [&](int a, int b) { return iv[a][1] < iv[b][1]; });
        int m = order.size();
        vector<long long> ends(m);
        for (int i = 0; i < m; i++) ends[i] = iv[order[i]][1];

        vector<array<long long, 5>> table(m + 1, array<long long, 5>{});
        for (int i = 1; i <= m; i++) {
            int cur = order[i - 1];
            int j = lower_bound(ends.begin(), ends.begin() + i - 1,
                                 iv[cur][0]) - ends.begin();
            table[i] = table[i - 1];
            for (int k = 1; k <= 4; k++) {
                long long take = (long long)iv[cur][2] + table[j][k - 1];
                table[i][k] = max(table[i - 1][k], take);
            }
        }
        return {ends, table};
    }

    // Best score, from the table above, using items ending before `threshold`.
    long long scoreBefore(vector<long long>& ends,
                          vector<array<long long, 5>>& table,
                          long long threshold, int k) {
        int pos = lower_bound(ends.begin(), ends.end(), threshold) - ends.begin();
        return table[pos][k];
    }

    // Mirror of buildScoreTable, built from the right: `order` sorted by
    // start time, table[i][k] = best score using order[i:], at most k.
    pair<vector<long long>, vector<array<long long, 5>>>
    buildSuffixTable(vector<int> order, vector<vector<int>>& iv) {
        sort(order.begin(), order.end(),
             [&](int a, int b) { return iv[a][0] < iv[b][0]; });
        int m = order.size();
        vector<long long> starts(m);
        for (int i = 0; i < m; i++) starts[i] = iv[order[i]][0];

        vector<array<long long, 5>> table(m + 1, array<long long, 5>{});
        for (int i = m - 1; i >= 0; i--) {
            int cur = order[i];
            int j = upper_bound(starts.begin(), starts.end(),
                                 (long long)iv[cur][1]) - starts.begin();
            table[i] = table[i + 1];
            for (int k = 1; k <= 4; k++) {
                long long take = (long long)iv[cur][2] + table[j][k - 1];
                table[i][k] = max(table[i + 1][k], take);
            }
        }
        return {starts, table};
    }

    // Best score, from the table above, using items starting after `threshold`.
    long long scoreAfter(vector<long long>& starts,
                         vector<array<long long, 5>>& table,
                         long long threshold, int k) {
        int pos = upper_bound(starts.begin(), starts.end(), threshold) - starts.begin();
        return table[pos][k];
    }

    vector<int> maximumWeight(vector<vector<int>>& intervals) {
        int n = intervals.size();

        // 1) The max score, using every interval sorted by end time.
        vector<int> allIds(n);
        iota(allIds.begin(), allIds.end(), 0);
        auto [fullEnds, fullTable] = buildScoreTable(allIds, intervals);
        long long bestScore = fullTable[n][4];

        // 2) The score alone doesn't say WHICH intervals. Fix indices
        // smallest-first: at each remaining budget, rebuild both tables on
        // whatever is still compatible with what's already chosen, then take
        // the smallest index whose best completion still hits the target
        // score exactly.
        vector<int> chosen;
        vector<pair<int, int>> takenBounds; // (start, end) already chosen
        vector<bool> used(n, false);
        int budget = 4;
        long long total = 0;

        while (budget > 0) {
            vector<int> free;
            for (int i = 0; i < n; i++) {
                if (used[i]) continue;
                bool blocked = false;
                for (auto& [l, r] : takenBounds)
                    if (!(intervals[i][1] < l || r < intervals[i][0])) blocked = true;
                if (!blocked) free.push_back(i);
            }
            if (free.empty()) break;

            auto [ends, leftTable] = buildScoreTable(free, intervals);
            auto [starts, rightTable] = buildSuffixTable(free, intervals);
            long long need = bestScore - total;

            sort(free.begin(), free.end());
            int pick = -1;
            for (int i : free) {
                long long bestSplit = LLONG_MIN;
                for (int a = 0; a < budget; a++) {
                    long long before = scoreBefore(ends, leftTable, intervals[i][0], a);
                    long long after =
                        scoreAfter(starts, rightTable, intervals[i][1], budget - 1 - a);
                    bestSplit = max(bestSplit, before + after);
                }
                if (intervals[i][2] + bestSplit == need) { pick = i; break; }
            }
            if (pick < 0) break;

            chosen.push_back(pick);
            total += intervals[pick][2];
            takenBounds.push_back({intervals[pick][0], intervals[pick][1]});
            used[pick] = true;
            budget--;
        }

        sort(chosen.begin(), chosen.end());
        return chosen;
    }
};
