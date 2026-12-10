// ===========================================================
// 3. Longest Substring Without Repeating Characters
// Difficulty: Medium
// Tags: Hash Table, String, Sliding Window
// URL:
// https://leetcode.com/problems/longest-substring-without-repeating-characters/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===========================================================

// -----------------------------------------------------------
// Approach 1 of 2: Grow From Every Start
// Time: O(n²) Space: O(n)
// -----------------------------------------------------------
class Solution {
    public int lengthOfLongestSubstring(String s) {
        int n = s.length();
        int best = 0;
        // try every starting index
        for (int start = 0; start < n; start++) {
            // characters in this window
            Set<Character> seen = new HashSet<>();
            int end = start;
            while (end < n && !seen.contains(s.charAt(end))) {
                seen.add(s.charAt(end));
                end++;
            }
            best = Math.max(best, end - start);
        }
        return best;
    }
}

// -----------------------------------------------------------
// Approach 2 of 2: Sliding Window, Last Seen (optimal)
// Time: O(n) Space: O(n)
// -----------------------------------------------------------
class Solution {
    public int lengthOfLongestSubstring(String s) {
        // last index of each character
        Map<Character, Integer> last = new HashMap<>();
        int best = 0;
        int left = 0;
        for (int right = 0; right < s.length(); right++) {
            char c = s.charAt(right);
            // a repeat inside the window
            if (last.containsKey(c) && last.get(c) >= left) {
                left = last.get(c) + 1;
            }
            last.put(c, right);
            best = Math.max(best, right - left + 1);
        }
        return best;
    }
}
