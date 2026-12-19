// =======================================================
// 1961. Check If String Is a Prefix of Array
// Difficulty: Easy
// Tags: Array, Two Pointers, String
// URL:
// https://leetcode.com/problems/check-if-string-is-a-prefix-of-array/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// =======================================================

// -------------------------------------------------------
// Approach 1 of 2: Build Each Prefix
// Time: O(m · n) Space: O(n)
// -------------------------------------------------------
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string built = "";
        for (int k = 0; k < words.size(); k++) {
            // glue on the next word
            built += words[k];
            if (built == s) {
                return true;
            }
            // already as long as s
            if (built.size() >= s.size()) {
                return false;
            }
        }
        return false;
    }
};

// -------------------------------------------------------
// Approach 2 of 2: One Pointer Through s (optimal)
// Time: O(n) Space: O(1)
// -------------------------------------------------------
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = s.size();
        // next character of s to match
        int pos = 0;
        for (int k = 0; k < words.size(); k++) {
            string w = words[k];
            for (int c = 0; c < w.size(); c++) {
                // s ran out or differs
                if (pos == n || s[pos] != w[c]) {
                    return false;
                }
                pos++;
            }
            // s ends on a word edge
            if (pos == n) {
                return true;
            }
        }
        return false;
    }
};

// -------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -------------------------------------------------------
class Solution {
public:
  bool isPrefixString(string s, vector<string>& words) {
    int n = s.size();
    // next character of s to match
    int pos = 0;
    for (int k = 0; k < words.size(); k++) {
      string w = words[k];
      for (int c = 0; c < w.size(); c++) {
        // s ran out or differs
        if (pos == n || s[pos] != w[c]) return false;
        pos++;
      }
      // s ends on a word edge
      if (pos == n) return true;
    }
    return false;
  }
};
