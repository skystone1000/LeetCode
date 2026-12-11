// ==========================================================
// 3983. Subsequence After One Replacement
// Difficulty: Medium
// Tags: Two Pointers, String
// URL:
// https://leetcode.com/problems/subsequence-after-one-replacement/
// 2 approaches, brute force -> optimal. Each block below is
// a complete class Solution: paste ONE of them into
// LeetCode.
// ==========================================================

// ----------------------------------------------------------
// Approach 1 of 2: Try Every Replacement
// Time: O(n·m) Space: O(1)
// ----------------------------------------------------------
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        // try a wildcard at every index of s
        for (int k = 0; k < n; k++) {
            int i = 0;
            int j = 0;
            while (i < n && j < m) {
                // k matches any letter
                if (i == k || s[i] == t[j]) {
                    i++;
                }
                j++;
            }
            if (i == n) {
                return true;
            }
        }
        return false;
    }
};

// ----------------------------------------------------------
// Approach 2 of 2: Prefix and Suffix Matching (optimal)
// Time: O(n + m) Space: O(n)
// ----------------------------------------------------------
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<int> left(n);
        vector<int> right(n);
        // left[i]: first free spot in t for s[i]
        int j = 0;
        for (int i = 0; i < n; i++) {
            left[i] = j;
            while (j < m && t[j] != s[i]) {
                j++;
            }
            j++;
        }
        // right[i]: start of the rest after s[i]
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            right[i] = j + 1;
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }
            j--;
        }
        // a free spot between the halves
        for (int i = 0; i < n; i++) {
            if (left[i] < right[i]) {
                return true;
            }
        }
        return false;
    }
};

// ----------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------
class Solution {
public:
  bool canMakeSubsequence(string s, string t) {
    int n = s.size(), m = t.size();
    vector<int> L(n), R(n);
    // first free spot in t for s[i]
    for (int i = 0, j = 0; i < n; i++, j++) {
      L[i] = j;
      while (j < m && t[j] != s[i]) j++;
    }
    // where the rest after s[i] starts
    for (int i = n - 1, j = m - 1; i >= 0; i--, j--) {
      R[i] = j + 1;
      while (j >= 0 && t[j] != s[i]) j--;
    }
    // a free spot between both halves
    for (int i = 0; i < n; i++) if (L[i] < R[i]) return true;
    return false;
  }
};
