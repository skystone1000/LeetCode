// ====================================================================================
// 2409. Count Days Spent Together
// Difficulty: Easy
// Tags: Math, String
// URL: https://leetcode.com/problems/count-days-spent-together/
// 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ====================================================================================

// ------------------------------------------------------------------------------------
// Approach 1 of 2: Check Every Day
// Time: O(365) Space: O(1)
// ------------------------------------------------------------------------------------
class Solution {
    private static final int[] DAYS = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    private int day(String d) {
        int m = Integer.parseInt(d.substring(0, 2));
        int total = Integer.parseInt(d.substring(3));
        // add every full month before m
        for (int i = 0; i < m - 1; i++) total += DAYS[i];
        return total;
    }

    public int countDaysTogether(String arriveAlice, String leaveAlice,
                                 String arriveBob, String leaveBob) {
        int a1 = day(arriveAlice), a2 = day(leaveAlice);
        int b1 = day(arriveBob), b2 = day(leaveBob);
        int count = 0;
        // test every day of the year
        for (int d = 1; d <= 365; d++)
            // both must be in Rome on day d
            if (a1 <= d && d <= a2 && b1 <= d && d <= b2) count++;
        return count;
    }
}

// ------------------------------------------------------------------------------------
// Approach 2 of 2: Overlap the Two Ranges (optimal)
// Time: O(1) Space: O(1)
// ------------------------------------------------------------------------------------
class Solution {
    private static final int[] DAYS = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    private int day(String d) {
        int m = Integer.parseInt(d.substring(0, 2));
        int total = Integer.parseInt(d.substring(3));
        // add every full month before m
        for (int i = 0; i < m - 1; i++) total += DAYS[i];
        return total;
    }

    public int countDaysTogether(String arriveAlice, String leaveAlice,
                                 String arriveBob, String leaveBob) {
        // the later arrival, the earlier leave
        int start = Math.max(day(arriveAlice), day(arriveBob));
        int end = Math.min(day(leaveAlice), day(leaveBob));
        // no overlap gives zero
        return Math.max(0, end - start + 1);
    }
}
