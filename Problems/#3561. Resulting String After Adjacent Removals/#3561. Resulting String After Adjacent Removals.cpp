// =================================================
// 3561. Resulting String After Adjacent Removals
// Difficulty: Medium
// Tags: String, Stack, Simulation
// URL:
// https://leetcode.com/problems/resulting-string-after-adjacent-removals/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// =================================================

// -------------------------------------------------
// Approach 1 of 2: Simulate the Removals
// Time: O(n²) Space: O(n)
// -------------------------------------------------
class Solution {
public:
    string resultingString(string s) {
        bool removed = true;
        // keep going while a pair was removed
        while (removed) {
            removed = false;
            // find the leftmost consecutive pair
            for (int i = 0; i + 1 < s.size(); i++) {
                int diff = abs(s[i] - s[i + 1]);
                if (diff == 1 || diff == 25) {
                    // erase both letters
                    s.erase(i, 2);
                    removed = true;
                    break;
                }
            }
        }
        return s;
    }
};

// -------------------------------------------------
// Approach 2 of 2: Stack (optimal)
// Time: O(n) Space: O(n)
// -------------------------------------------------
class Solution {
public:
    string resultingString(string s) {
        // the kept letters act as a stack
        string st = "";
        for (char c : s) {
            bool pair = false;
            if (!st.empty()) {
                int diff = abs(st.back() - c);
                pair = (diff == 1 || diff == 25);
            }
            // a pair cancels, otherwise keep c
            if (pair) {
                st.pop_back();
            } else {
                st.push_back(c);
            }
        }
        return st;
    }
};

// -------------------------------------------------
// Compact: the version shown in the 60-second Short
// -------------------------------------------------
class Solution {
public:
  string resultingString(string s) {
    // kept letters act as a stack
    string st = "";
    for (char c : s) {
      int d = 0;
      if (!st.empty()) d = abs(st.back() - c);
      // a pair cancels, else keep c
      if (d == 1 || d == 25) st.pop_back();
      else st.push_back(c);
    }
    return st;
  }
};
