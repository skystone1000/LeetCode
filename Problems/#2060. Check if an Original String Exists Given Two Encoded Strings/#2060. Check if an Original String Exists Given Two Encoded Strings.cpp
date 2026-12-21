// ===========================================================================
// 2060. Check if an Original String Exists Given Two Encoded Strings
// Difficulty: Hard
// Tags: String, Dynamic Programming
// URL:
// https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/
// 3 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 3: Walk Both Strings
// Time: O(3^(m+n)) Space: O(m + n)
// ---------------------------------------------------------------------------
class Solution {
public:
    string s1, s2;

    bool possiblyEquals(string a, string b) {
        s1 = a;
        s2 = b;
        // gap = letters written by s1 minus letters by s2
        return solve(0, 0, 0);
    }

    bool solve(int i, int j, int gap) {
        int m = s1.size(), n = s2.size();
        // both strings used up: equal only with no gap
        if (i == m && j == n) {
            return gap == 0;
        }
        // s1 has digits: read one, two or three of them
        if (i < m && isdigit(s1[i])) {
            int value = 0;
            for (int k = i; k < m && isdigit(s1[k]); k++) {
                value = value * 10 + (s1[k] - '0');
                if (solve(k + 1, j, gap + value)) return true;
            }
            return false;
        }
        // s2 has digits: the same, but the gap shrinks
        if (j < n && isdigit(s2[j])) {
            int value = 0;
            for (int k = j; k < n && isdigit(s2[k]); k++) {
                value = value * 10 + (s2[k] - '0');
                if (solve(i, k + 1, gap - value)) return true;
            }
            return false;
        }
        // s1 is ahead: its spare letter covers s2's letter
        if (gap > 0) {
            return j < n && solve(i, j + 1, gap - 1);
        }
        // s2 is ahead: its spare letter covers s1's letter
        if (gap < 0) {
            return i < m && solve(i + 1, j, gap + 1);
        }
        // no gap: two real letters must be equal
        if (i < m && j < n && s1[i] == s2[j]) {
            return solve(i + 1, j + 1, 0);
        }
        return false;
    }
};

// ---------------------------------------------------------------------------
// Approach 2 of 3: Remember Each State
// Time: O(m·n·d) Space: O(m·n·d)
// ---------------------------------------------------------------------------
class Solution {
public:
    string s1, s2;
    // memo[i][j][gap + 1000]: -1 unknown, 0 false, 1 true
    vector<vector<vector<int>>> memo;

    bool possiblyEquals(string a, string b) {
        s1 = a;
        s2 = b;
        int m = a.size(), n = b.size();
        memo.assign(m + 1, vector<vector<int>>(n + 1, vector<int>(2001, -1)));
        return solve(0, 0, 0);
    }

    bool solve(int i, int j, int gap) {
        int m = s1.size(), n = s2.size();
        // solved already: return the stored answer
        if (memo[i][j][gap + 1000] != -1) {
            return memo[i][j][gap + 1000] == 1;
        }
        bool answer = false;
        if (i == m && j == n) {
            answer = gap == 0;
        } else if (i < m && isdigit(s1[i])) {
            int value = 0;
            for (int k = i; k < m && isdigit(s1[k]) && !answer; k++) {
                value = value * 10 + (s1[k] - '0');
                answer = solve(k + 1, j, gap + value);
            }
        } else if (j < n && isdigit(s2[j])) {
            int value = 0;
            for (int k = j; k < n && isdigit(s2[k]) && !answer; k++) {
                value = value * 10 + (s2[k] - '0');
                answer = solve(i, k + 1, gap - value);
            }
        } else if (gap > 0) {
            answer = j < n && solve(i, j + 1, gap - 1);
        } else if (gap < 0) {
            answer = i < m && solve(i + 1, j, gap + 1);
        } else if (i < m && j < n && s1[i] == s2[j]) {
            answer = solve(i + 1, j + 1, 0);
        }
        // store the answer before returning it
        memo[i][j][gap + 1000] = answer ? 1 : 0;
        return answer;
    }
};

// ---------------------------------------------------------------------------
// Approach 3 of 3: Table of Reachable Gaps (optimal)
// Time: O(m·n·d) Space: O(m·n·d)
// ---------------------------------------------------------------------------
class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        int m = s1.size(), n = s2.size();
        // dp[i][j] = every gap some call can reach at (i, j)
        vector<vector<set<int>>> dp(m + 1, vector<set<int>>(n + 1));
        // the first call: nothing read, no gap
        dp[0][0].insert(0);
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                for (int gap : dp[i][j]) {
                    // s1 has digits: one, two or three of them
                    if (i < m && isdigit(s1[i])) {
                        int value = 0;
                        for (int k = i; k < m && isdigit(s1[k]); k++) {
                            value = value * 10 + (s1[k] - '0');
                            dp[k + 1][j].insert(gap + value);
                        }
                    // s2 has digits: the gap shrinks
                    } else if (j < n && isdigit(s2[j])) {
                        int value = 0;
                        for (int k = j; k < n && isdigit(s2[k]); k++) {
                            value = value * 10 + (s2[k] - '0');
                            dp[i][k + 1].insert(gap - value);
                        }
                    // s1 is ahead: cover one letter of s2
                    } else if (gap > 0) {
                        if (j < n) dp[i][j + 1].insert(gap - 1);
                    // s2 is ahead: cover one letter of s1
                    } else if (gap < 0) {
                        if (i < m) dp[i + 1][j].insert(gap + 1);
                    // no gap: the letters must be equal
                    } else if (i < m && j < n && s1[i] == s2[j]) {
                        dp[i + 1][j + 1].insert(0);
                    }
                }
            }
        }
        // the base case: both used up with no gap
        return dp[m][n].count(0) > 0;
    }
};

// ---------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------
class Solution {
public:
  bool possiblyEquals(string a, string b) {
    int m = a.size(), n = b.size();
    // dp[i][j]: every gap we can reach at (i, j)
    vector<vector<set<int>>> dp(m + 1, vector<set<int>>(n + 1));
    dp[0][0].insert(0);
    for (int i = 0; i <= m; i++)
      for (int j = 0; j <= n; j++)
        for (int g : dp[i][j])
          if (i < m && isdigit(a[i]))
            for (int k = i, v = 0; k < m && isdigit(a[k]); k++)
              v = v * 10 + a[k] - '0', dp[k + 1][j].insert(g + v);
          else if (j < n && isdigit(b[j]))
            for (int k = j, v = 0; k < n && isdigit(b[k]); k++)
              v = v * 10 + b[k] - '0', dp[i][k + 1].insert(g - v);
          else if (g > 0) { if (j < n) dp[i][j + 1].insert(g - 1); }
          else if (g < 0) { if (i < m) dp[i + 1][j].insert(g + 1); }
          else if (i < m && j < n && a[i] == b[j]) dp[i + 1][j + 1].insert(0);
    return dp[m][n].count(0);
  }
};
