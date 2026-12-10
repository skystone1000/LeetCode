// =========================================================================
// 2243. Calculate Digit Sum of a String
// Difficulty: Easy
// Tags: String, Simulation
// URL: https://leetcode.com/problems/calculate-digit-sum-of-a-string/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =========================================================================

// -------------------------------------------------------------------------
// Approach 1 of 2: Cut Out Each Group
// Time: O(n log_k n) Space: O(n)
// -------------------------------------------------------------------------
class Solution {
    public String digitSum(String s, int k) {
        // keep going while s is too long
        while (s.length() > k) {
            StringBuilder next = new StringBuilder();
            for (int i = 0; i < s.length(); i += k) {
                // cut out one group
                int end = Math.min(i + k, s.length());
                String group = s.substring(i, end);
                int sum = 0;
                for (int j = 0; j < group.length(); j++) {
                    sum += group.charAt(j) - '0';
                }
                next.append(sum);
            }
            s = next.toString();
        }
        return s;
    }
}

// -------------------------------------------------------------------------
// Approach 2 of 2: One Pass Per Round (optimal)
// Time: O(n log_k n) Space: O(n)
// -------------------------------------------------------------------------
class Solution {
    public String digitSum(String s, int k) {
        // keep going while s is too long
        while (s.length() > k) {
            StringBuilder next = new StringBuilder();
            int sum = 0;
            for (int i = 0; i < s.length(); i++) {
                // add this digit to the group
                sum += s.charAt(i) - '0';
                // a group ends every k digits
                boolean groupEnds = (i + 1) % k == 0 || i + 1 == s.length();
                if (groupEnds) {
                    next.append(sum);
                    sum = 0;
                }
            }
            s = next.toString();
        }
        return s;
    }
}
