// =================================================================
// 2086. Minimum Number of Food Buckets to Feed the Hamsters
// Difficulty: Medium
// Tags: String, Dynamic Programming, Greedy
// URL:
// https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// =================================================================

// -----------------------------------------------------------------
// Approach 1 of 2: Try Every Placement
// Time: O(2^n · n) Space: O(n)
// -----------------------------------------------------------------
class Solution {
    int best = -1;

    public int minimumBuckets(String hamsters) {
        tryAll(hamsters.toCharArray(), 0, 0);
        return best;
    }

    // decide spot i, then the rest
    void tryAll(char[] s, int i, int used) {
        int n = s.length;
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
    boolean allFed(char[] s) {
        int n = s.length;
        for (int i = 0; i < n; i++) {
            if (s[i] == 'H') {
                boolean left = i > 0 && s[i - 1] == 'B';
                boolean right = i + 1 < n && s[i + 1] == 'B';
                if (!left && !right) {
                    return false;
                }
            }
        }
        return true;
    }
}

// -----------------------------------------------------------------
// Approach 2 of 2: Greedy, Right Side First (optimal)
// Time: O(n) Space: O(1)
// -----------------------------------------------------------------
class Solution {
    public int minimumBuckets(String hamsters) {
        int n = hamsters.length();
        int buckets = 0;
        int i = 0;
        while (i < n) {
            if (hamsters.charAt(i) == '.') {
                // empty spot: move on
                i += 1;
            } else if (i + 1 < n && hamsters.charAt(i + 1) == '.') {
                // a right bucket feeds i + 2 too
                buckets += 1;
                i += 3;
            } else if (i > 0 && hamsters.charAt(i - 1) == '.') {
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
}
