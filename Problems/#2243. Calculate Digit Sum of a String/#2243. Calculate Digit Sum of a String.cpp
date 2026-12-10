// ====================================================================
// 2243. Calculate Digit Sum of a String
// Difficulty: Easy
// Tags: String, Simulation
// URL: https://leetcode.com/problems/calculate-digit-sum-of-a-string/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ====================================================================

// --------------------------------------------------------------------
// Approach 1 of 2: Cut Out Each Group
// Time: O(n log_k n) Space: O(n)
// --------------------------------------------------------------------
class Solution {
public:
    string digitSum(string s, int k) {
        // keep going while s is too long
        while (s.size() > k) {
            string next = "";
            for (int i = 0; i < s.size(); i += k) {
                // cut out one group
                string group = s.substr(i, k);
                int sum = 0;
                for (char c : group) {
                    sum += c - '0';
                }
                next += to_string(sum);
            }
            s = next;
        }
        return s;
    }
};

// --------------------------------------------------------------------
// Approach 2 of 2: One Pass Per Round (optimal)
// Time: O(n log_k n) Space: O(n)
// --------------------------------------------------------------------
class Solution {
public:
    string digitSum(string s, int k) {
        // keep going while s is too long
        while (s.size() > k) {
            string next = "";
            int sum = 0;
            for (int i = 0; i < s.size(); i++) {
                // add this digit to the group
                sum += s[i] - '0';
                // a group ends every k digits
                bool groupEnds = (i + 1) % k == 0 || i + 1 == s.size();
                if (groupEnds) {
                    next += to_string(sum);
                    sum = 0;
                }
            }
            s = next;
        }
        return s;
    }
};

// --------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------------
class Solution {
public:
  string digitSum(string s, int k) {
    while (s.size() > k) {
      string next = "";
      int sum = 0;
      for (int i = 0; i < s.size(); i++) {
        sum += s[i] - '0';
        // close the group every k digits
        if ((i + 1) % k == 0 || i + 1 == s.size()) {
          next += to_string(sum);
          sum = 0;
        }
      }
      s = next;
    }
    return s;
  }
};
