// =============================================================
// 2911. Minimum Changes to Make K Semi-palindromes
// Difficulty: Hard
// Tags: Two Pointers, String, Dynamic Programming
// URL:
// https://leetcode.com/problems/minimum-changes-to-make-k-semi-palindromes/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// =============================================================

// -------------------------------------------------------------
// Approach 1 of 3: Try Every Split
// Time: O(2ⁿ · n²) Space: O(k)
// -------------------------------------------------------------
class Solution {
    public int minimumChanges(String s, int k) {
        return best(s, s.length(), k);
    }

    // changes to make s[i..j] semi-palindrome
    private int cost(String s, int i, int j) {
        int len = j - i + 1;
        int result = len;
        // try every divisor d of len
        for (int d = 1; d < len; d++) {
            if (len % d != 0) {
                continue;
            }
            int changes = 0;
            // group r: i + r, i + r + d, ...
            for (int r = 0; r < d; r++) {
                int lo = i + r;
                int hi = j - d + 1 + r;
                // compare the group end to end
                while (lo < hi) {
                    if (s.charAt(lo) != s.charAt(hi)) {
                        changes++;
                    }
                    lo += d;
                    hi -= d;
                }
            }
            result = Math.min(result, changes);
        }
        return result;
    }

    // fewest changes for the first i letters in parts
    private int best(String s, int i, int parts) {
        if (parts == 1) {
            // one piece: all of the first i letters
            return cost(s, 0, i - 1);
        }
        int result = i;
        // the last piece is s[j..i-1]
        for (int j = 2 * (parts - 1); j + 2 <= i; j++) {
            int rest = best(s, j, parts - 1);
            result = Math.min(result, rest + cost(s, j, i - 1));
        }
        return result;
    }
}

// -------------------------------------------------------------
// Approach 2 of 3: Remember Every Answer
// Time: O(n³ log n) Space: O(n²)
// -------------------------------------------------------------
class Solution {
    int[][] memo;
    int[][] price;

    public int minimumChanges(String s, int k) {
        int n = s.length();
        // -1 means not solved yet
        memo = new int[n + 1][k + 1];
        price = new int[n][n];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }
        for (int[] row : price) {
            Arrays.fill(row, -1);
        }
        return best(s, n, k);
    }

    // changes to make s[i..j] semi-palindrome
    private int cost(String s, int i, int j) {
        // already priced?
        if (price[i][j] != -1) {
            return price[i][j];
        }
        int len = j - i + 1;
        int result = len;
        // try every divisor d of len
        for (int d = 1; d < len; d++) {
            if (len % d != 0) {
                continue;
            }
            int changes = 0;
            // group r: i + r, i + r + d, ...
            for (int r = 0; r < d; r++) {
                int lo = i + r;
                int hi = j - d + 1 + r;
                // compare the group end to end
                while (lo < hi) {
                    if (s.charAt(lo) != s.charAt(hi)) {
                        changes++;
                    }
                    lo += d;
                    hi -= d;
                }
            }
            result = Math.min(result, changes);
        }
        price[i][j] = result;
        return result;
    }

    // fewest changes for the first i letters in parts
    private int best(String s, int i, int parts) {
        if (parts == 1) {
            // one piece: all of the first i letters
            return cost(s, 0, i - 1);
        }
        // already solved?
        if (memo[i][parts] != -1) {
            return memo[i][parts];
        }
        int result = i;
        // the last piece is s[j..i-1]
        for (int j = 2 * (parts - 1); j + 2 <= i; j++) {
            int rest = best(s, j, parts - 1);
            result = Math.min(result, rest + cost(s, j, i - 1));
        }
        memo[i][parts] = result;
        return result;
    }
}

// -------------------------------------------------------------
// Approach 3 of 3: Fill the Table (optimal)
// Time: O(n³ log n) Space: O(n²)
// -------------------------------------------------------------
class Solution {
    public int minimumChanges(String s, int k) {
        int n = s.length();
        int big = 1000000;
        // price[i][j]: changes for s[i..j]
        int[][] price = new int[n][n];
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                price[i][j] = cost(s, i, j);
            }
        }
        // t[i][p]: first i letters in p pieces
        int[][] t = new int[n + 1][k + 1];
        for (int[] row : t) {
            Arrays.fill(row, big);
        }
        for (int i = 2; i <= n; i++) {
            // one piece: all of the first i letters
            t[i][1] = price[0][i - 1];
        }
        for (int p = 2; p <= k; p++) {
            for (int i = 2 * p; i <= n; i++) {
                // the last piece is s[j..i-1]
                for (int j = 2 * (p - 1); j + 2 <= i; j++) {
                    int total = t[j][p - 1] + price[j][i - 1];
                    t[i][p] = Math.min(t[i][p], total);
                }
            }
        }
        return t[n][k];
    }

    // changes to make s[i..j] semi-palindrome
    private int cost(String s, int i, int j) {
        int len = j - i + 1;
        int result = len;
        // try every divisor d of len
        for (int d = 1; d < len; d++) {
            if (len % d != 0) {
                continue;
            }
            int changes = 0;
            // group r: i + r, i + r + d, ...
            for (int r = 0; r < d; r++) {
                int lo = i + r;
                int hi = j - d + 1 + r;
                // compare the group end to end
                while (lo < hi) {
                    if (s.charAt(lo) != s.charAt(hi)) {
                        changes++;
                    }
                    lo += d;
                    hi -= d;
                }
            }
            result = Math.min(result, changes);
        }
        return result;
    }
}
