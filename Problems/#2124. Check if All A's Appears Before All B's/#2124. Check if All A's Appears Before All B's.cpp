// ====================================================
// 2124. Check if All A's Appears Before All B's
// Difficulty: Easy
// Tags: String
// URL:
// https://leetcode.com/problems/check-if-all-as-appears-before-all-bs/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ====================================================

// ----------------------------------------------------
// Approach 1 of 2: Check Every Pair
// Time: O(n²) Space: O(1)
// ----------------------------------------------------
class Solution {
public:
    bool checkString(string s) {
        int n = s.size();
        // try every pair i before j
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                // a 'b' with an 'a' after it
                if (s[i] == 'b' && s[j] == 'a') {
                    return false;
                }
            }
        }
        return true;
    }
};

// ----------------------------------------------------
// Approach 2 of 2: Check Neighbours (optimal)
// Time: O(n) Space: O(1)
// ----------------------------------------------------
class Solution {
public:
    bool checkString(string s) {
        // check each neighbouring pair
        for (int i = 1; i < s.size(); i++) {
            // a 'b' right before an 'a'
            if (s[i - 1] == 'b' && s[i] == 'a') {
                return false;
            }
        }
        return true;
    }
};

// ----------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------
class Solution {
public:
  bool checkString(string s) {
    // check each letter and the one before it
    for (int i = 1; i < s.size(); i++) {
      // a 'b' right before an 'a' fails
      if (s[i - 1] == 'b' && s[i] == 'a') return false;
    }
    return true;
  }
};
