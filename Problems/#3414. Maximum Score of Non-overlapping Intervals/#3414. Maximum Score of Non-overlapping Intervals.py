# ============================================================
# 3414. Maximum Score of Non-overlapping Intervals
# Difficulty : Hard
# Tags       : Array, Binary Search, Dynamic Programming, Sorting
# URL        : https://leetcode.com/problems/maximum-score-of-non-overlapping-intervals/
# ============================================================
from bisect import bisect_left, bisect_right
from typing import List


class Solution:
    def maximumWeight(self, intervals: List[List[int]]) -> List[int]:
        n = len(intervals)

        # table[i][k] = best score using the first i intervals of `order`
        # (order must already be sorted by end time), picking at most k.
        def build_score_table(order):
            order = sorted(order, key=lambda i: intervals[i][1])
            ends = [intervals[i][1] for i in order]
            table = [[0] * 5 for _ in range(len(order) + 1)]
            for i in range(1, len(order) + 1):
                cur = order[i - 1]
                j = bisect_left(ends, intervals[cur][0], 0, i - 1)
                table[i] = table[i - 1][:]
                for k in range(1, 5):
                    table[i][k] = max(table[i - 1][k], intervals[cur][2] + table[j][k - 1])
            return ends, table

        # Best score using items (from the table above) that end before `threshold`.
        def score_before(ends, table, threshold, k):
            return table[bisect_left(ends, threshold)][k]

        # Mirror of build_score_table, built from the right: `order` sorted by
        # start time, table[i][k] = best score using order[i:], at most k.
        def build_suffix_table(order):
            order = sorted(order, key=lambda i: intervals[i][0])
            starts = [intervals[i][0] for i in order]
            m = len(order)
            table = [[0] * 5 for _ in range(m + 1)]
            for i in range(m - 1, -1, -1):
                cur = order[i]
                j = bisect_right(starts, intervals[cur][1])
                table[i] = table[i + 1][:]
                for k in range(1, 5):
                    table[i][k] = max(table[i + 1][k], intervals[cur][2] + table[j][k - 1])
            return starts, table

        # Best score using items (from the table above) that start after `threshold`.
        def score_after(starts, table, threshold, k):
            return table[bisect_right(starts, threshold)][k]

        # 1) The max score, using every interval sorted by end time.
        _, full_table = build_score_table(list(range(n)))
        best_score = full_table[n][4]

        # 2) The score alone doesn't say WHICH intervals. Fix indices
        # smallest-first: at each remaining budget, rebuild both tables on
        # whatever is still compatible with what's already chosen, then take
        # the smallest index whose best completion still hits the target
        # score exactly.
        chosen = []
        taken_bounds = []  # (start, end) of intervals already chosen
        remaining = list(range(n))
        budget = 4
        total = 0

        while budget > 0:
            free = [
                i for i in remaining
                if all(intervals[i][1] < l or r < intervals[i][0] for l, r in taken_bounds)
            ]
            if not free:
                break

            ends, left_table = build_score_table(free)
            starts, right_table = build_suffix_table(free)
            need = best_score - total

            pick = None
            for i in sorted(free):
                l, r, w = intervals[i]
                best_split = max(
                    score_before(ends, left_table, l, a) + score_after(starts, right_table, r, budget - 1 - a)
                    for a in range(budget)
                )
                if w + best_split == need:
                    pick = i
                    break

            if pick is None:
                break

            chosen.append(pick)
            total += intervals[pick][2]
            taken_bounds.append((intervals[pick][0], intervals[pick][1]))
            remaining.remove(pick)
            budget -= 1

        return sorted(chosen)


if __name__ == "__main__":
    import random
    import itertools

    def brute(intervals):
        n = len(intervals)
        best_score = -1
        best_idx = None
        for size in range(5):
            for combo in itertools.combinations(range(n), size):
                ok = True
                for a in range(len(combo)):
                    for b in range(a + 1, len(combo)):
                        i, j = combo[a], combo[b]
                        li, ri, _ = intervals[i]
                        lj, rj, _ = intervals[j]
                        if not (ri < lj or rj < li):
                            ok = False
                            break
                    if not ok:
                        break
                if not ok:
                    continue
                score = sum(intervals[i][2] for i in combo)
                idx_sorted = sorted(combo)
                if score > best_score or (score == best_score and (best_idx is None or idx_sorted < best_idx)):
                    best_score = score
                    best_idx = idx_sorted
        return best_score, best_idx

    ex1 = [[1, 3, 2], [4, 5, 2], [1, 5, 5], [6, 9, 3], [6, 7, 1], [8, 9, 1]]
    ex2 = [[5, 8, 1], [6, 7, 7], [4, 7, 3], [9, 10, 6], [7, 8, 2], [11, 14, 3], [3, 5, 5]]
    sol = Solution()
    print("ex1", sol.maximumWeight(ex1), "expect [2, 3]")
    print("ex2", sol.maximumWeight(ex2), "expect [1, 3, 5, 6]")

    random.seed(2024)
    fails = 0
    trials = 6000
    for t in range(trials):
        n = random.randint(1, 9)
        intervals = []
        for _ in range(n):
            l = random.randint(1, 6)
            r = l + random.randint(0, 3)
            w = random.randint(1, 3)
            intervals.append([l, r, w])
        s_expected, idx_expected = brute(intervals)
        idx_got = sol.maximumWeight(intervals)
        s_got = sum(intervals[i][2] for i in idx_got)
        if s_got != s_expected or idx_got != idx_expected:
            fails += 1
            print("MISMATCH", intervals, "expected", s_expected, idx_expected, "got", s_got, idx_got)
            if fails > 5:
                break
    print(f"trials={trials} fails={fails}")
