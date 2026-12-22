// ==================================================================
// 3545. Minimum Deletions for At Most K Distinct Characters
// Difficulty: Easy
// Tags: Hash Table, String, Greedy, Sorting, Counting
// URL:
// https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==================================================================

// ------------------------------------------------------------------
// Approach 1 of 2: Try Every Set to Keep
// Time: O(n + 2^u) Space: O(u)
// ------------------------------------------------------------------
class Solution {
    int best = Integer.MAX_VALUE;

    public int minDeletion(String s, int k) {
        // count each letter
        int[] cnt = new int[26];
        for (char c : s.toCharArray()) {
            cnt[c - 'a']++;
        }
        // keep the letters that appear
        List<Integer> counts = new ArrayList<>();
        for (int x : cnt) {
            if (x > 0) {
                counts.add(x);
            }
        }
        tryAll(counts, 0, k, 0);
        return best;
    }

    // keep or delete letter i, then go on
    void tryAll(List<Integer> counts, int i, int left, int deleted) {
        if (i == counts.size()) {
            best = Math.min(best, deleted);
            return;
        }
        // keep it while there is room
        if (left > 0) {
            tryAll(counts, i + 1, left - 1, deleted);
        }
        // or delete every copy of it
        tryAll(counts, i + 1, left, deleted + counts.get(i));
    }
}

// ------------------------------------------------------------------
// Approach 2 of 2: Delete the Rarest Letters (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------------------------
class Solution {
    public int minDeletion(String s, int k) {
        // count each letter
        int[] cnt = new int[26];
        for (char c : s.toCharArray()) {
            cnt[c - 'a']++;
        }
        // keep the letters that appear
        List<Integer> counts = new ArrayList<>();
        for (int x : cnt) {
            if (x > 0) {
                counts.add(x);
            }
        }
        // rarest letters first
        Collections.sort(counts);
        int extra = counts.size() - k;
        int deletions = 0;
        // delete the extra rarest letters
        for (int i = 0; i < extra; i++) {
            deletions += counts.get(i);
        }
        return deletions;
    }
}
