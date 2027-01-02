// ========================================================
// 1796. Second Largest Digit in a String
// Difficulty: Easy
// Tags: Hash Table, String
// URL:
// https://leetcode.com/problems/second-largest-digit-in-a-string/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// ========================================================

// --------------------------------------------------------
// Approach 1 of 2: Sort the Digits
// Time: O(n log n) Space: O(n)
// --------------------------------------------------------
class Solution {
public:
    int secondHighest(string s) {
        // keep every digit we see
        vector<int> digits;
        for (char ch : s) {
            if (isdigit(ch)) {
                digits.push_back(ch - '0');
            }
        }
        // largest first
        sort(digits.begin(), digits.end(), greater<int>());
        // the first one below the top
        for (int d : digits) {
            if (d < digits[0]) {
                return d;
            }
        }
        return -1;
    }
};

// --------------------------------------------------------
// Approach 2 of 2: Track the Top Two (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------------------
class Solution {
public:
    int secondHighest(string s) {
        // -1 means none found yet
        int first = -1;
        int second = -1;
        for (char ch : s) {
            // skip the letters
            if (!isdigit(ch)) {
                continue;
            }
            int d = ch - '0';
            if (d > first) {
                // old top drops to second
                second = first;
                first = d;
            } else if (d < first && d > second) {
                // it sits between the two
                second = d;
            }
        }
        return second;
    }
};

// --------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------
class Solution {
public:
  int secondHighest(string s) {
    // -1 means none found yet
    int first = -1, second = -1;
    for (char ch : s) {
      // skip the letters
      if (!isdigit(ch)) continue;
      int d = ch - '0';
      if (d > first) {
        // old top drops to second
        second = first;
        first = d;
      } else if (d < first && d > second) {
        second = d;
      }
    }
    return second;
  }
};
