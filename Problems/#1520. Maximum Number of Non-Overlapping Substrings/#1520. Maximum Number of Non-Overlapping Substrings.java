// ============================================================
// 1520. Maximum Number of Non-Overlapping Substrings
// Difficulty : Hard
// Tags       : Hash Table, String, Greedy, Sorting
// URL        : https://leetcode.com/problems/maximum-number-of-non-overlapping-substrings/
// ============================================================
class Solution {
    public List<String> maxNumOfSubstrings(String s) {
        int n = s.length();
        // first[c] / last[c] = the outermost indices letter c occupies.
        int[] first = new int[26], last = new int[26];
        Arrays.fill(first, -1);
        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            if (first[c] < 0) first[c] = i;
            last[c] = i;
        }
        List<String> res = new ArrayList<>();
        int right = -1;            // right edge of the last piece taken
        for (int i = 0; i < n; i++) {
            int c = s.charAt(i) - 'a';
            // A valid piece can only begin at a letter's FIRST occurrence.
            if (i != first[c]) continue;
            int j = last[c];
            boolean ok = true;
            // Push the right edge out to swallow every letter met inside.
            for (int k = i; k <= j; k++) {
                int d = s.charAt(k) - 'a';
                // A letter that began before i would drag the left edge back.
                if (first[d] < i) { ok = false; break; }
                j = Math.max(j, last[d]);
            }
            if (!ok) continue;
            // Clear of the last piece taken -> this opens a new slot.
            if (i > right) res.add("");
            right = j;
            // Nested inside it -> replace it. That is the shortest-total rule.
            res.set(res.size() - 1, s.substring(i, j + 1));
        }
        return res;
    }
}
