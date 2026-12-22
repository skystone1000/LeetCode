# ===========================================================
# 3545. Minimum Deletions for At Most K Distinct Characters
# Difficulty: Easy
# Tags: Hash Table, String, Greedy, Sorting, Counting
# URL:
# https://leetcode.com/problems/minimum-deletions-for-at-most-k-distinct-characters/
# 2 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ===========================================================

# -----------------------------------------------------------
# Approach 1 of 2: Try Every Set to Keep
# Time: O(n + 2^u) Space: O(u)
# -----------------------------------------------------------
class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        # count each letter
        cnt = [0] * 26
        for c in s:
            cnt[ord(c) - ord('a')] += 1
        # keep the letters that appear
        counts = []
        for x in cnt:
            if x > 0:
                counts.append(x)
        self.best = len(s)
        self.tryAll(counts, 0, k, 0)
        return self.best

    # keep or delete letter i, then go on
    def tryAll(self, counts, i, left, deleted):
        if i == len(counts):
            self.best = min(self.best, deleted)
            return
        # keep it while there is room
        if left > 0:
            self.tryAll(counts, i + 1, left - 1, deleted)
        # or delete every copy of it
        self.tryAll(counts, i + 1, left, deleted + counts[i])

# -----------------------------------------------------------
# Approach 2 of 2: Delete the Rarest Letters (optimal)
# Time: O(n) Space: O(1)
# -----------------------------------------------------------
class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        # count each letter
        cnt = [0] * 26
        for c in s:
            cnt[ord(c) - ord('a')] += 1
        # keep the letters that appear
        counts = []
        for x in cnt:
            if x > 0:
                counts.append(x)
        # rarest letters first
        counts.sort()
        extra = len(counts) - k
        deletions = 0
        # delete the extra rarest letters
        for i in range(extra):
            deletions += counts[i]
        return deletions
