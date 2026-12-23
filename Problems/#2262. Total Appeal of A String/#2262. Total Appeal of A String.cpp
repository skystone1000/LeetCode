// ================================================
// 2262. Total Appeal of A String
// Difficulty: Hard
// Tags: Hash Table, String, Dynamic Programming
// URL:
// https://leetcode.com/problems/total-appeal-of-a-string/
// 3 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ================================================

// ------------------------------------------------
// Approach 1 of 3: Grow Every Substring
// Time: O(n^2) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long total = 0;
        // every start of a substring
        for (int start = 0; start < n; start++) {
            vector<bool> seen(26, false);
            int distinct = 0;
            // grow the end one step
            for (int end = start; end < n; end++) {
                int c = s[end] - 'a';
                // a new character adds one
                if (!seen[c]) {
                    seen[c] = true;
                    distinct++;
                }
                total += distinct;
            }
        }
        return total;
    }
};

// ------------------------------------------------
// Approach 2 of 3: Running Sum by End
// Time: O(n) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    long long appealSum(string s) {
        // last index of each letter
        vector<int> last(26, -1);
        // appeal sum of substrings that end here
        long long ending = 0;
        long long total = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            int c = s[i] - 'a';
            // starts after last[c] gain one
            ending += i - last[c];
            total += ending;
            last[c] = i;
        }
        return total;
    }
};

// ------------------------------------------------
// Approach 3 of 3: Count Each Character's Share
// (optimal)
// Time: O(n) Space: O(1)
// ------------------------------------------------
class Solution {
public:
    long long appealSum(string s) {
        long long n = s.size();
        // last index of each letter
        vector<long long> last(26, -1);
        long long total = 0;
        for (long long i = 0; i < n; i++) {
            int c = s[i] - 'a';
            // starts after last copy times
            // every end
            total += (i - last[c]) * (n - i);
            last[c] = i;
        }
        return total;
    }
};

// ------------------------------------------------
// Compact: the version shown in the 60-second
// Short
// ------------------------------------------------
class Solution {
public:
  long long appealSum(string s) {
    long long n = s.size(), total = 0;
    // last index of each letter
    vector<long long> last(26, -1);
    for (long long i = 0; i < n; i++) {
      int c = s[i] - 'a';
      // starts after last copy × ends
      total += (i - last[c]) * (n - i);
      last[c] = i;
    }
    return total;
  }
};
