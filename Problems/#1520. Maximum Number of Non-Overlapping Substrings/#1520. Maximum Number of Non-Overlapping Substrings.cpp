// ============================================================
// 1520. Maximum Number of Non-Overlapping Substrings
// Difficulty : Hard
// Tags       : Hash Table, String, Greedy, Sorting
// URL        : https://leetcode.com/problems/maximum-number-of-non-overlapping-substrings/
// ============================================================
class Solution {
public:
    vector<string> maxNumOfSubstrings(string s) {
        const int n = s.size();
        // first[c] / last[c] = the outermost indices letter c occupies.
        vector<int> first(26, -1), last(26, -1);
        for (int i = 0; i < n; ++i) {
            const int c = s[i] - 'a';
            if (first[c] < 0) first[c] = i;
            last[c] = i;
        }
        vector<string> res;
        int right = -1;            // right edge of the last piece taken
        for (int i = 0; i < n; ++i) {
            const int c = s[i] - 'a';
            // A valid piece can only begin at a letter's FIRST occurrence.
            if (i != first[c]) continue;
            int j = last[c];
            bool ok = true;
            // Push the right edge out to swallow every letter met inside.
            for (int k = i; k <= j; ++k) {
                const int d = s[k] - 'a';
                // A letter that began before i would drag the left edge back.
                if (first[d] < i) { ok = false; break; }
                j = max(j, last[d]);
            }
            if (!ok) continue;
            // Clear of the last piece taken -> this opens a new slot.
            if (i > right) res.push_back("");
            right = j;
            // Nested inside it -> replace it. That is the shortest-total rule.
            res.back() = s.substr(i, j - i + 1);
        }
        return res;
    }
};
