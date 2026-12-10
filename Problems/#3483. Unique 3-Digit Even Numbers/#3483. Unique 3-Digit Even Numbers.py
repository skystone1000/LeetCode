# ============================================================
# 3483. Unique 3-Digit Even Numbers
# Difficulty : Easy
# Tags       : Array, Hash Table, Recursion, Enumeration
# URL        : https://leetcode.com/problems/unique-3-digit-even-numbers/
# ============================================================
from collections import Counter
from typing import List


class Solution:
    def totalNumbers(self, digits: List[int]) -> int:
        # Only ten digit values exist, so the input collapses to ten counts.
        cnt = Counter(digits)

        ans = 0
        # Hundreds starts at 1, so a leading zero is impossible by construction.
        for a in range(1, 10):
            if not cnt[a]:
                continue
            cnt[a] -= 1                      # claim this copy
            for b in range(10):              # tens: any digit still free
                if not cnt[b]:
                    continue
                cnt[b] -= 1
                # Units steps by 2, so every number reached here is even.
                for c in range(0, 10, 2):
                    if cnt[c]:
                        ans += 1
                cnt[b] += 1                  # put it back
            cnt[a] += 1
        # Every (a, b, c) the loops reach is a different number, so no set.
        return ans
