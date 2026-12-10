# ===================================================
# 3561. Resulting String After Adjacent Removals
# Difficulty: Medium
# Tags: String, Stack, Simulation
# URL:
# https://leetcode.com/problems/resulting-string-after-adjacent-removals/
# 2 approaches, brute force -> optimal. Each block
# below is a complete class Solution: paste ONE of
# them into LeetCode.
# ===================================================

# ---------------------------------------------------
# Approach 1 of 2: Simulate the Removals
# Time: O(n²) Space: O(n)
# ---------------------------------------------------
class Solution:
    def resultingString(self, s: str) -> str:
        removed = True
        # keep going while a pair was removed
        while removed:
            removed = False
            # find the leftmost consecutive pair
            for i in range(len(s) - 1):
                diff = abs(ord(s[i]) - ord(s[i + 1]))
                if diff == 1 or diff == 25:
                    # cut both letters out
                    s = s[:i] + s[i + 2:]
                    removed = True
                    break
        return s

# ---------------------------------------------------
# Approach 2 of 2: Stack (optimal)
# Time: O(n) Space: O(n)
# ---------------------------------------------------
class Solution:
    def resultingString(self, s: str) -> str:
        # the kept letters act as a stack
        st = []
        for c in s:
            pair = False
            if st:
                diff = abs(ord(st[-1]) - ord(c))
                pair = diff == 1 or diff == 25
            # a pair cancels, otherwise keep c
            if pair:
                st.pop()
            else:
                st.append(c)
        return "".join(st)
