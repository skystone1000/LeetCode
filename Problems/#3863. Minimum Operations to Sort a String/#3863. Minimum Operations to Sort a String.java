// ====================================================================
// 3863. Minimum Operations to Sort a String
// Difficulty: Medium
// Tags: String, Sorting, Greedy
// URL:
// https://leetcode.com/problems/minimum-operations-to-sort-a-string/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ====================================================================

// --------------------------------------------------------------------
// Approach 1 of 2: Simulate the Two Sorts
// Time: O(n log n) Space: O(n)
// --------------------------------------------------------------------
class Solution {
    public int minOperations(String s) {
        // the string we have to reach
        String target = sorted(s, 0, s.length());
        if (s.equals(target)) return 0;
        // try every order of up to three sorts
        List<String> level = List.of(s);
        for (int ops = 1; ops <= 3; ops++) {
            List<String> next = new ArrayList<>();
            for (String t : level) {
                // all but the last, or all but the first
                String head = sorted(t, 0, t.length() - 1);
                String tail = sorted(t, 1, t.length());
                for (String u : new String[] {head, tail}) {
                    if (u.equals(target)) return ops;
                    next.add(u);
                }
            }
            level = next;
        }
        // two letters out of order never sort
        return -1;
    }

    // sort the characters in [from, to)
    private String sorted(String t, int from, int to) {
        char[] c = t.toCharArray();
        Arrays.sort(c, from, to);
        return new String(c);
    }
}

// --------------------------------------------------------------------
// Approach 2 of 2: Check the Ends (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------------------------------
class Solution {
    public int minOperations(String s) {
        int n = s.length();
        char lo = 'z', hi = 'a';
        boolean sorted = true;
        // one pass: smallest, largest, and order
        for (int i = 0; i < n; i++) {
            lo = (char) Math.min(lo, s.charAt(i));
            hi = (char) Math.max(hi, s.charAt(i));
            if (i > 0 && s.charAt(i - 1) > s.charAt(i)) sorted = false;
        }
        // already sorted: nothing to do
        if (sorted) return 0;
        // two letters can't be sorted in parts
        if (n == 2) return -1;
        // one end already right: sort the rest
        if (s.charAt(0) == lo || s.charAt(n - 1) == hi) return 1;
        // carry lo to the front, or hi to the back
        if (s.indexOf(lo) < n - 1 || s.lastIndexOf(hi) > 0) return 2;
        // lo only last, hi only first
        return 3;
    }
}
