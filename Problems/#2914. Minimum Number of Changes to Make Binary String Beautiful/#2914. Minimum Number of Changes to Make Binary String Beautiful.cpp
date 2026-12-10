// ============================================
// 2914. Minimum Number of Changes to Make
// Binary String Beautiful
// Difficulty: Medium
// Tags: String
// URL:
// https://leetcode.com/problems/minimum-number-of-changes-to-make-binary-string-beautiful/
// 2 approaches, brute force -> optimal. Each
// block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ============================================

// --------------------------------------------
// Approach 1 of 2: Grow Even Runs
// Time: O(n) Space: O(n)
// --------------------------------------------
class Solution {
public:
    int minChanges(string s) {
        int changes = 0;
        // size of the current run
        int run = 1;
        for (int i = 1; i < s.size(); i++) {
            if (s[i] == s[i - 1]) {
                // same: the run grows
                run++;
            } else if (run % 2 == 1) {
                // odd: make it match
                s[i] = s[i - 1];
                changes++;
                run++;
            } else {
                // even: start a new run
                run = 1;
            }
        }
        return changes;
    }
};

// --------------------------------------------
// Approach 2 of 2: Check Every Pair (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------
class Solution {
public:
    int minChanges(string s) {
        int changes = 0;
        // look at s two at a time
        for (int i = 0; i < s.size(); i += 2) {
            // mixed pair: one change
            if (s[i] != s[i + 1]) {
                changes++;
            }
        }
        return changes;
    }
};

// --------------------------------------------
// Compact: the version shown in the 60-second
// Short
// --------------------------------------------
class Solution {
public:
  int minChanges(string s) {
    int changes = 0;
    // check s two characters at a time
    for (int i = 0; i < s.size(); i += 2) {
      // a mixed pair needs one change
      if (s[i] != s[i + 1]) changes++;
    }
    return changes;
  }
};
