// ==================================================
// 3863. Minimum Operations to Sort a String
// Difficulty: Medium
// Tags: String, Sorting, Greedy
// URL:
// https://leetcode.com/problems/minimum-operations-to-sort-a-string/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ==================================================

// --------------------------------------------------
// Approach 1 of 2: Simulate the Two Sorts
// Time: O(n log n) Space: O(n)
// --------------------------------------------------
class Solution {
public:
    int minOperations(string s) {
        // the string we have to reach
        string target = s;
        sort(target.begin(), target.end());
        if (s == target) return 0;
        // only two windows ever matter
        auto head = [](string t) {
            sort(t.begin(), t.end() - 1);
            return t;
        };
        auto tail = [](string t) {
            sort(t.begin() + 1, t.end());
            return t;
        };
        // try every order of up to three sorts
        vector<string> level = {s};
        for (int ops = 1; ops <= 3; ++ops) {
            vector<string> next;
            for (string& t : level) {
                for (string u : {head(t), tail(t)}) {
                    if (u == target) return ops;
                    next.push_back(u);
                }
            }
            level = next;
        }
        // two letters out of order never sort
        return -1;
    }
};

// --------------------------------------------------
// Approach 2 of 2: Check the Ends (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------------
class Solution {
public:
    int minOperations(string s) {
        int n = s.size();
        // already sorted: nothing to do
        if (is_sorted(s.begin(), s.end())) return 0;
        // two letters can't be sorted in parts
        if (n == 2) return -1;
        char lo = *min_element(s.begin(), s.end());
        char hi = *max_element(s.begin(), s.end());
        // one end already right: sort the rest
        if (s[0] == lo || s[n - 1] == hi) return 1;
        // one sort can carry lo to the front
        if ((int)s.find(lo) < n - 1) return 2;
        // or one sort carries hi to the back
        if ((int)s.rfind(hi) > 0) return 2;
        // lo only last, hi only first
        return 3;
    }
};

// --------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------
class Solution {
public:
  int minOperations(string s) {
    int n = s.size();
    // already sorted: nothing to do
    if (is_sorted(s.begin(), s.end())) return 0;
    // two letters can't be sorted in parts
    if (n == 2) return -1;
    char lo = *min_element(s.begin(), s.end());
    char hi = *max_element(s.begin(), s.end());
    // one end already right: sort the rest
    if (s[0] == lo || s[n - 1] == hi) return 1;
    // one sort can carry lo to the front
    if ((int)s.find(lo) < n - 1) return 2;
    // or one sort carries hi to the back
    if ((int)s.rfind(hi) > 0) return 2;
    // lo only last, hi only first
    return 3;
  }
};
