// =================================================================
// 3545. Minimum Deletions for At Most K Distinct Characters
// Difficulty: Easy
// Tags: Hash Table, String, Greedy, Sorting, Counting
// URL:
// https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// =================================================================

// -----------------------------------------------------------------
// Approach 1 of 2: Try Every Set to Keep
// Time: O(n + 2^u) Space: O(u)
// -----------------------------------------------------------------
class Solution {
public:
    int best = INT_MAX;

    int minDeletion(string s, int k) {
        // count each letter
        vector<int> cnt(26, 0);
        for (char c : s) {
            cnt[c - 'a']++;
        }
        // keep the letters that appear
        vector<int> counts;
        for (int x : cnt) {
            if (x > 0) {
                counts.push_back(x);
            }
        }
        tryAll(counts, 0, k, 0);
        return best;
    }

    // keep or delete letter i, then go on
    void tryAll(vector<int>& counts, int i, int left, int deleted) {
        if (i == counts.size()) {
            best = min(best, deleted);
            return;
        }
        // keep it while there is room
        if (left > 0) {
            tryAll(counts, i + 1, left - 1, deleted);
        }
        // or delete every copy of it
        tryAll(counts, i + 1, left, deleted + counts[i]);
    }
};

// -----------------------------------------------------------------
// Approach 2 of 2: Delete the Rarest Letters (optimal)
// Time: O(n) Space: O(1)
// -----------------------------------------------------------------
class Solution {
public:
    int minDeletion(string s, int k) {
        // count each letter
        vector<int> cnt(26, 0);
        for (char c : s) {
            cnt[c - 'a']++;
        }
        // keep the letters that appear
        vector<int> counts;
        for (int x : cnt) {
            if (x > 0) {
                counts.push_back(x);
            }
        }
        // rarest letters first
        sort(counts.begin(), counts.end());
        int extra = counts.size() - k;
        int deletions = 0;
        // delete the extra rarest letters
        for (int i = 0; i < extra; i++) {
            deletions += counts[i];
        }
        return deletions;
    }
};

// -----------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------------------
class Solution {
public:
  int minDeletion(string s, int k) {
    // count every letter
    vector<int> cnt(26, 0);
    for (char c : s) cnt[c - 'a']++;
    // keep the letters that appear
    vector<int> f;
    for (int x : cnt)
      if (x > 0) f.push_back(x);
    // rarest letters first
    sort(f.begin(), f.end());
    int del = 0;
    // delete the extra rarest ones
    for (int i = 0; i + k < f.size(); i++)
      del += f[i];
    return del;
  }
};
