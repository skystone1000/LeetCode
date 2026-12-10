// =====================================================================
// 2409. Count Days Spent Together
// Difficulty: Easy
// Tags: Math, String
// URL: https://leetcode.com/problems/count-days-spent-together/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// =====================================================================

// ---------------------------------------------------------------------
// Approach 1 of 2: Check Every Day
// Time: O(365) Space: O(1)
// ---------------------------------------------------------------------
class Solution {
    int day(const string& d) {
        static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        int m = stoi(d.substr(0, 2)), total = stoi(d.substr(3));
        // add every full month before m
        for (int i = 0; i < m - 1; i++) total += days[i];
        return total;
    }

public:
    int countDaysTogether(string arriveAlice, string leaveAlice,
                          string arriveBob, string leaveBob) {
        int a1 = day(arriveAlice), a2 = day(leaveAlice);
        int b1 = day(arriveBob), b2 = day(leaveBob);
        int count = 0;
        // test every day of the year
        for (int d = 1; d <= 365; d++)
            // both must be in Rome on day d
            if (a1 <= d && d <= a2 && b1 <= d && d <= b2) count++;
        return count;
    }
};

// ---------------------------------------------------------------------
// Approach 2 of 2: Overlap the Two Ranges (optimal)
// Time: O(1) Space: O(1)
// ---------------------------------------------------------------------
class Solution {
    int day(const string& d) {
        static const int days[] = {31,28,31,30,31,30,31,31,30,31,30,31};
        int m = stoi(d.substr(0, 2)), total = stoi(d.substr(3));
        // add every full month before m
        for (int i = 0; i < m - 1; i++) total += days[i];
        return total;
    }

public:
    int countDaysTogether(string arriveAlice, string leaveAlice,
                          string arriveBob, string leaveBob) {
        // the later arrival, the earlier leave
        int start = max(day(arriveAlice), day(arriveBob));
        int end = min(day(leaveAlice), day(leaveBob));
        // no overlap gives zero
        return max(0, end - start + 1);
    }
};

// ---------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------
class Solution {
  int day(string d) {
    int m[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int t = stoi(d.substr(3));
    // add each full month before it
    for (int i = 0; i < stoi(d.substr(0, 2)) - 1; i++) t += m[i];
    return t;
  }
public:
  int countDaysTogether(string aA, string lA, string aB, string lB) {
    // later arrival, earlier leave
    int s = max(day(aA), day(aB));
    int e = min(day(lA), day(lB));
    // no overlap gives zero
    return max(0, e - s + 1);
  }
};
