# =======================================================================================================
# 2409. Count Days Spent Together
# Difficulty: Easy
# Tags: Math, String
# URL: https://leetcode.com/problems/count-days-spent-together/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE of them
# into LeetCode.
# =======================================================================================================

# -------------------------------------------------------------------------------------------------------
# Approach 1 of 2: Check Every Day
# Time: O(365) Space: O(1)
# -------------------------------------------------------------------------------------------------------
class Solution:
    def countDaysTogether(self, arriveAlice: str, leaveAlice: str, arriveBob: str, leaveBob: str) -> int:
        days = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]

        # MM-DD to a day of the year
        def day(d):
            return sum(days[:int(d[:2]) - 1]) + int(d[3:])

        a1, a2 = day(arriveAlice), day(leaveAlice)
        b1, b2 = day(arriveBob), day(leaveBob)
        # test every day of the year
        return sum(1 for d in range(1, 366) if a1 <= d <= a2 and b1 <= d <= b2)

# -------------------------------------------------------------------------------------------------------
# Approach 2 of 2: Overlap the Two Ranges (optimal)
# Time: O(1) Space: O(1)
# -------------------------------------------------------------------------------------------------------
class Solution:
    def countDaysTogether(self, arriveAlice: str, leaveAlice: str, arriveBob: str, leaveBob: str) -> int:
        days = [31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31]

        # MM-DD to a day of the year
        def day(d):
            return sum(days[:int(d[:2]) - 1]) + int(d[3:])

        # the later arrival, the earlier leave
        start = max(day(arriveAlice), day(arriveBob))
        end = min(day(leaveAlice), day(leaveBob))
        # no overlap gives zero
        return max(0, end - start + 1)
