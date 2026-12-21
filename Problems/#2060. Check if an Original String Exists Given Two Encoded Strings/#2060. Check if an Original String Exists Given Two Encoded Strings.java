// =====================================================================================
// 2060. Check if an Original String Exists Given Two Encoded Strings
// Difficulty: Hard
// Tags: String, Dynamic Programming
// URL:
// https://leetcode.com/problems/check-if-an-original-string-exists-given-two-encoded-strings/
// 3 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// =====================================================================================

// -------------------------------------------------------------------------------------
// Approach 1 of 3: Walk Both Strings
// Time: O(3^(m+n)) Space: O(m + n)
// -------------------------------------------------------------------------------------
class Solution {
    String s1, s2;

    public boolean possiblyEquals(String a, String b) {
        s1 = a;
        s2 = b;
        // gap = letters written by s1 minus letters by s2
        return solve(0, 0, 0);
    }

    boolean solve(int i, int j, int gap) {
        int m = s1.length(), n = s2.length();
        // both strings used up: equal only with no gap
        if (i == m && j == n) {
            return gap == 0;
        }
        // s1 has digits: read one, two or three of them
        if (i < m && Character.isDigit(s1.charAt(i))) {
            int value = 0;
            for (int k = i; k < m && Character.isDigit(s1.charAt(k)); k++) {
                value = value * 10 + (s1.charAt(k) - '0');
                if (solve(k + 1, j, gap + value)) return true;
            }
            return false;
        }
        // s2 has digits: the same, but the gap shrinks
        if (j < n && Character.isDigit(s2.charAt(j))) {
            int value = 0;
            for (int k = j; k < n && Character.isDigit(s2.charAt(k)); k++) {
                value = value * 10 + (s2.charAt(k) - '0');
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
        if (i < m && j < n && s1.charAt(i) == s2.charAt(j)) {
            return solve(i + 1, j + 1, 0);
        }
        return false;
    }
}

// -------------------------------------------------------------------------------------
// Approach 2 of 3: Remember Each State
// Time: O(m·n·d) Space: O(m·n·d)
// -------------------------------------------------------------------------------------
class Solution {
    String s1, s2;
    // memo[i][j][gap + 1000]: 0 unknown, 1 true, 2 false
    int[][][] memo;

    public boolean possiblyEquals(String a, String b) {
        s1 = a;
        s2 = b;
        memo = new int[a.length() + 1][b.length() + 1][2001];
        return solve(0, 0, 0);
    }

    boolean solve(int i, int j, int gap) {
        int m = s1.length(), n = s2.length();
        // solved already: return the stored answer
        if (memo[i][j][gap + 1000] != 0) {
            return memo[i][j][gap + 1000] == 1;
        }
        boolean answer = false;
        if (i == m && j == n) {
            answer = gap == 0;
        } else if (i < m && Character.isDigit(s1.charAt(i))) {
            int value = 0;
            for (int k = i; k < m && Character.isDigit(s1.charAt(k)) && !answer; k++) {
                value = value * 10 + (s1.charAt(k) - '0');
                answer = solve(k + 1, j, gap + value);
            }
        } else if (j < n && Character.isDigit(s2.charAt(j))) {
            int value = 0;
            for (int k = j; k < n && Character.isDigit(s2.charAt(k)) && !answer; k++) {
                value = value * 10 + (s2.charAt(k) - '0');
                answer = solve(i, k + 1, gap - value);
            }
        } else if (gap > 0) {
            answer = j < n && solve(i, j + 1, gap - 1);
        } else if (gap < 0) {
            answer = i < m && solve(i + 1, j, gap + 1);
        } else if (i < m && j < n && s1.charAt(i) == s2.charAt(j)) {
            answer = solve(i + 1, j + 1, 0);
        }
        // store the answer before returning it
        memo[i][j][gap + 1000] = answer ? 1 : 2;
        return answer;
    }
}

// -------------------------------------------------------------------------------------
// Approach 3 of 3: Table of Reachable Gaps (optimal)
// Time: O(m·n·d) Space: O(m·n·d)
// -------------------------------------------------------------------------------------
class Solution {
    public boolean possiblyEquals(String s1, String s2) {
        int m = s1.length(), n = s2.length();
        // dp[i][j] = every gap some call can reach at (i, j)
        Set<Integer>[][] dp = new HashSet[m + 1][n + 1];
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) dp[i][j] = new HashSet<>();
        }
        // the first call: nothing read, no gap
        dp[0][0].add(0);
        for (int i = 0; i <= m; i++) {
            for (int j = 0; j <= n; j++) {
                for (int gap : dp[i][j]) {
                    // s1 has digits: one, two or three of them
                    if (i < m && Character.isDigit(s1.charAt(i))) {
                        int value = 0;
                        for (int k = i; k < m && Character.isDigit(s1.charAt(k)); k++) {
                            value = value * 10 + (s1.charAt(k) - '0');
                            dp[k + 1][j].add(gap + value);
                        }
                    // s2 has digits: the gap shrinks
                    } else if (j < n && Character.isDigit(s2.charAt(j))) {
                        int value = 0;
                        for (int k = j; k < n && Character.isDigit(s2.charAt(k)); k++) {
                            value = value * 10 + (s2.charAt(k) - '0');
                            dp[i][k + 1].add(gap - value);
                        }
                    // s1 is ahead: cover one letter of s2
                    } else if (gap > 0) {
                        if (j < n) dp[i][j + 1].add(gap - 1);
                    // s2 is ahead: cover one letter of s1
                    } else if (gap < 0) {
                        if (i < m) dp[i + 1][j].add(gap + 1);
                    // no gap: the letters must be equal
                    } else if (i < m && j < n && s1.charAt(i) == s2.charAt(j)) {
                        dp[i + 1][j + 1].add(0);
                    }
                }
            }
        }
        // the base case: both used up with no gap
        return dp[m][n].contains(0);
    }
}
