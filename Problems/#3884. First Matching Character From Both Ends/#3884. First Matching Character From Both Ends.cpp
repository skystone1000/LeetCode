// =======================================
// 3884. First Matching Character From
// Both Ends
// Difficulty: Easy
// Tags: Two Pointers, String
// URL:
// https://leetcode.com/problems/first-matching-character-from-both-ends/
// 2 approaches, brute force -> optimal.
// Each block below is a complete class
// Solution: paste ONE of them into
// LeetCode.
// =======================================

// ---------------------------------------
// Approach 1 of 2: Reverse and Compare
// Time: O(n) Space: O(n)
// ---------------------------------------
class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.size();
        // reversed copy of s
        string t = "";
        for (int k = n - 1; k >= 0; k--) {
            t += s[k];
        }
        // first index that agrees
        for (int i = 0; i < n; i++) {
            if (s[i] == t[i]) {
                return i;
            }
        }
        return -1;
    }
};

// ---------------------------------------
// Approach 2 of 2: Two Pointers (optimal)
// Time: O(n) Space: O(1)
// ---------------------------------------
class Solution {
public:
    int firstMatchingIndex(string s) {
        // one pointer at each end
        int i = 0;
        int j = s.size() - 1;
        // stop once they cross
        while (i <= j) {
            // both ends agree
            if (s[i] == s[j]) {
                return i;
            }
            i++;
            j--;
        }
        return -1;
    }
};

// ---------------------------------------
// Compact: the version shown in the
// 60-second Short
// ---------------------------------------
class Solution {
public:
  int firstMatchingIndex(string s) {
    // one pointer at each end
    int i = 0;
    int j = s.size() - 1;
    // stop once they cross
    while (i <= j) {
      // both ends agree
      if (s[i] == s[j]) return i;
      i++;
      j--;
    }
    return -1;
  }
};
