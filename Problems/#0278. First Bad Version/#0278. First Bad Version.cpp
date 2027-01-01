// ======================================
// 278. First Bad Version
// Difficulty: Easy
// Tags: Binary Search, Interactive
// URL:
// https://leetcode.com/problems/first-bad-version/
// 2 approaches, brute force -> optimal.
// Each block below is a complete class
// Solution: paste ONE of them into
// LeetCode.
// ======================================

// --------------------------------------
// Approach 1 of 2: Linear Scan
// Time: O(n) Space: O(1)
// --------------------------------------
class Solution {
public:
    int firstBadVersion(int n) {
        // ask each version in order
        for (int v = 1; v < n; v++) {
            // first bad one found
            if (isBadVersion(v)) {
                return v;
            }
        }
        // every earlier one was good
        return n;
    }
};

// --------------------------------------
// Approach 2 of 2: Binary Search
// (optimal)
// Time: O(log n) Space: O(1)
// --------------------------------------
class Solution {
public:
    int firstBadVersion(int n) {
        // the answer is always in lo..hi
        int lo = 1;
        int hi = n;
        while (lo < hi) {
            // half the gap: no overflow
            int mid = lo + (hi - lo) / 2;
            if (isBadVersion(mid)) {
                // mid or an earlier one
                hi = mid;
            } else {
                // a later one
                lo = mid + 1;
            }
        }
        return lo;
    }
};

// --------------------------------------
// Compact: the version shown in the
// 60-second Short
// --------------------------------------
class Solution {
public:
  int firstBadVersion(int n) {
    // the answer stays in lo..hi
    int lo = 1;
    int hi = n;
    while (lo < hi) {
      // half the gap: no overflow
      int mid = lo + (hi - lo) / 2;
      // bad: mid or earlier
      if (isBadVersion(mid)) hi = mid;
      // good: somewhere later
      else lo = mid + 1;
    }
    return lo;
  }
};
