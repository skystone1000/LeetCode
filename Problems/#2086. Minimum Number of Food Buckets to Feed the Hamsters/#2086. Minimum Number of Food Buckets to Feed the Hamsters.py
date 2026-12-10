# ======================================================================
# 2086. Minimum Number of Food Buckets to Feed the Hamsters
# Difficulty: Medium
# Tags: String, Dynamic Programming, Greedy
# URL:
# https://leetcode.com/problems/minimum-number-of-food-buckets-to-feed-the-hamsters/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# ======================================================================

# ----------------------------------------------------------------------
# Approach 1 of 2: Try Every Placement
# Time: O(2^n · n) Space: O(n)
# ----------------------------------------------------------------------
class Solution:
    def minimumBuckets(self, hamsters: str) -> int:
        self.best = -1
        self.tryAll(list(hamsters), 0, 0)
        return self.best

    # decide spot i, then the rest
    def tryAll(self, s, i, used):
        n = len(s)
        if i == n:
            # every spot is decided
            if self.allFed(s) and (self.best == -1 or used < self.best):
                self.best = used
            return
        # leave spot i as it is
        self.tryAll(s, i + 1, used)
        # or put a bucket there
        if s[i] == '.':
            s[i] = 'B'
            self.tryAll(s, i + 1, used + 1)
            s[i] = '.'

    # does every hamster have a bucket?
    def allFed(self, s):
        n = len(s)
        for i in range(n):
            if s[i] == 'H':
                left = i > 0 and s[i - 1] == 'B'
                right = i + 1 < n and s[i + 1] == 'B'
                if not left and not right:
                    return False
        return True

# ----------------------------------------------------------------------
# Approach 2 of 2: Greedy, Right Side First (optimal)
# Time: O(n) Space: O(1)
# ----------------------------------------------------------------------
class Solution:
    def minimumBuckets(self, hamsters: str) -> int:
        n = len(hamsters)
        buckets = 0
        i = 0
        while i < n:
            if hamsters[i] == '.':
                # empty spot: move on
                i += 1
            elif i + 1 < n and hamsters[i + 1] == '.':
                # a right bucket feeds i + 2 too
                buckets += 1
                i += 3
            elif i > 0 and hamsters[i - 1] == '.':
                # only the left spot is free
                buckets += 1
                i += 1
            else:
                # no free spot beside it
                return -1
        return buckets
