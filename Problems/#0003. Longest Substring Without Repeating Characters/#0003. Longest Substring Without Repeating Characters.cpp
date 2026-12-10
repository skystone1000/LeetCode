// =====================================================
// 3. Longest Substring Without Repeating Characters
// Difficulty: Medium
// Tags: Hash Table, String, Sliding Window
// URL:
// https://leetcode.com/problems/longest-substring-without-repeating-characters/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of them
// into LeetCode.
// =====================================================

// -----------------------------------------------------
// Approach 1 of 2: Grow From Every Start
// Time: O(n²) Space: O(n)
// -----------------------------------------------------
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n = s.size();
        int best = 0;
        // try every starting index
        for (int start = 0; start < n; start++) {
            // characters in this window
            unordered_set<char> seen;
            int end = start;
            while (end < n && seen.count(s[end]) == 0) {
                seen.insert(s[end]);
                end++;
            }
            best = max(best, end - start);
        }
        return best;
    }
};

// -----------------------------------------------------
// Approach 2 of 2: Sliding Window, Last Seen (optimal)
// Time: O(n) Space: O(n)
// -----------------------------------------------------
class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        // last index of each character
        unordered_map<char, int> last;
        int n = s.size();
        int best = 0;
        int left = 0;
        for (int right = 0; right < n; right++) {
            char c = s[right];
            // a repeat inside the window
            if (last.count(c) && last[c] >= left) {
                left = last[c] + 1;
            }
            last[c] = right;
            best = max(best, right - left + 1);
        }
        return best;
    }
};

// -----------------------------------------------------
// Compact: the version shown in the 60-second Short
// -----------------------------------------------------
class Solution {
public:
  int lengthOfLongestSubstring(string s) {
    // last index of each character
    unordered_map<char, int> last;
    int best = 0;
    int left = 0;
    for (int r = 0; r < s.size(); r++) {
      char c = s[r];
      // a repeat inside the window
      if (last.count(c) && last[c] >= left) {
        left = last[c] + 1;
      }
      last[c] = r;
      best = max(best, r - left + 1);
    }
    return best;
  }
};
