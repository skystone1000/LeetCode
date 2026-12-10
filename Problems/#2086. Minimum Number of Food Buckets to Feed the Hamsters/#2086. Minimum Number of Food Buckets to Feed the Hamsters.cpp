// ==========================================================
// 2086. Minimum Number of Food Buckets to Feed the Hamsters
// Difficulty: Medium
// Tags: String, Dynamic Programming, Greedy
// URL:
// https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
// 2 approaches, brute force -> optimal. Each block below is
// a complete class Solution: paste ONE of them into
// LeetCode.
// ==========================================================

// ----------------------------------------------------------
// Approach 1 of 2: Try Every Placement
// Time: O(2^n · n) Space: O(n)
// ----------------------------------------------------------
class Solution {
public:
    int best = -1;

    int minimumBuckets(string hamsters) {
        tryAll(hamsters, 0, 0);
        return best;
    }

    // decide spot i, then the rest
    void tryAll(string& s, int i, int used) {
        int n = s.size();
        if (i == n) {
            // every spot is decided
            if (allFed(s) && (best == -1 || used < best)) {
                best = used;
            }
            return;
        }
        // leave spot i as it is
        tryAll(s, i + 1, used);
        // or put a bucket there
        if (s[i] == '.') {
            s[i] = 'B';
            tryAll(s, i + 1, used + 1);
            s[i] = '.';
        }
    }

    // does every hamster have a bucket?
    bool allFed(string& s) {
        int n = s.size();
        for (int i = 0; i < n; i++) {
            if (s[i] == 'H') {
                bool left = i > 0 && s[i - 1] == 'B';
                bool right = i + 1 < n && s[i + 1] == 'B';
                if (!left && !right) {
                    return false;
                }
            }
        }
        return true;
    }
};

// ----------------------------------------------------------
// Approach 2 of 2: Greedy, Right Side First (optimal)
// Time: O(n) Space: O(1)
// ----------------------------------------------------------
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int buckets = 0;
        int i = 0;
        while (i < n) {
            if (hamsters[i] == '.') {
                // empty spot: move on
                i += 1;
            } else if (i + 1 < n && hamsters[i + 1] == '.') {
                // a right bucket feeds i + 2 too
                buckets += 1;
                i += 3;
            } else if (i > 0 && hamsters[i - 1] == '.') {
                // only the left spot is free
                buckets += 1;
                i += 1;
            } else {
                // no free spot beside it
                return -1;
            }
        }
        return buckets;
    }
};

// ----------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------
class Solution {
public:
  int minimumBuckets(string h) {
    int n = h.size(), b = 0, i = 0;
    while (i < n) {
      if (h[i] == '.') i += 1;
      // right spot feeds two
      else if (i + 1 < n && h[i + 1] == '.') {
        b++;
        i += 3;
      } else if (i > 0 && h[i - 1] == '.') {
        b++;
        i += 1;
      } else return -1;
    }
    return b;
  }
};
