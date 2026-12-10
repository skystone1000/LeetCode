# ============================================================
# 1520. Maximum Number of Non-Overlapping Substrings
# Difficulty : Hard
# Tags       : Hash Table, String, Greedy, Sorting
# URL        : https://leetcode.com/problems/maximum-number-of-non-overlapping-substrings/
# ============================================================
class Solution:
    def maxNumOfSubstrings(self, s: str) -> List[str]:
        # first[c] / last[c] = the outermost indices letter c occupies.
        first, last = {}, {}
        for i, ch in enumerate(s):
            if ch not in first:
                first[ch] = i
            last[ch] = i
        res = []
        right = -1                      # right edge of the last piece taken
        for i, ch in enumerate(s):
            # A valid piece can only begin at a letter's FIRST occurrence.
            if i != first[ch]:
                continue
            j, k, ok = last[ch], i, True
            # Push the right edge out to swallow every letter met inside.
            while k <= j:
                # A letter that began before i would drag the left edge back.
                if first[s[k]] < i:
                    ok = False
                    break
                j = max(j, last[s[k]])
                k += 1
            if not ok:
                continue
            if i > right:               # clear of the last piece -> new slot
                res.append("")
            right = j
            res[-1] = s[i:j + 1]        # nested -> replace, shortest total
        return res
