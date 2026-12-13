// ============================================
// 1844. Replace All Digits with Characters
// Difficulty: Easy
// Tags: String
// URL:
// https://leetcode.com/problems/replace-all-digits-with-characters/
// 2 approaches, brute force -> optimal. Each
// block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ============================================

// --------------------------------------------
// Approach 1 of 2: Count Up One Step at a Time
// Time: O(n·d) Space: O(n)
// --------------------------------------------
class Solution {
public:
    string replaceDigits(string s) {
        string res = s;
        for (int i = 1; i < s.size(); i += 2) {
            char c = s[i - 1];
            int steps = s[i] - '0';
            // move one letter at a time
            for (int k = 0; k < steps; k++) {
                c++;
            }
            res[i] = c;
        }
        return res;
    }
};

// --------------------------------------------
// Approach 2 of 2: Character Arithmetic
// (optimal)
// Time: O(n) Space: O(n)
// --------------------------------------------
class Solution {
public:
    string replaceDigits(string s) {
        string res = s;
        for (int i = 1; i < s.size(); i += 2) {
            // jump to the shifted letter
            res[i] = s[i - 1] + (s[i] - '0');
        }
        return res;
    }
};

// --------------------------------------------
// Compact: the version shown in the 60-second
// Short
// --------------------------------------------
class Solution {
public:
  string replaceDigits(string s) {
    // the digits sit at odd indices
    for (int i = 1; i < s.size(); i += 2)
      // letter before plus the digit
      s[i] = s[i - 1] + (s[i] - '0');
    return s;
  }
};
