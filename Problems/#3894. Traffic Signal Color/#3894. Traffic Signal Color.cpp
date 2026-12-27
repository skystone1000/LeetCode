// =================================================
// 3894. Traffic Signal Color
// Difficulty: Easy
// Tags: Math, String, Simulation
// URL:
// https://leetcode.com/problems/traffic-signal-color/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// =================================================

// -------------------------------------------------
// Approach 1 of 2: Lookup Table
// Time: O(T) Space: O(T)
// -------------------------------------------------
class Solution {
public:
    string trafficSignal(int timer) {
        // a label for every timer value
        vector<string> table(1001, "Invalid");
        table[0] = "Green";
        table[30] = "Orange";
        for (int t = 31; t <= 90; t++) {
            table[t] = "Red";
        }
        return table[timer];
    }
};

// -------------------------------------------------
// Approach 2 of 2: Check Each Rule (optimal)
// Time: O(1) Space: O(1)
// -------------------------------------------------
class Solution {
public:
    string trafficSignal(int timer) {
        if (timer == 0) return "Green";
        if (timer == 30) return "Orange";
        // above 30 and at most 90
        if (timer > 30 && timer <= 90) return "Red";
        // no rule matched
        return "Invalid";
    }
};

// -------------------------------------------------
// Compact: the version shown in the 60-second Short
// -------------------------------------------------
class Solution {
public:
  string trafficSignal(int t) {
    if (t == 0) return "Green";
    if (t == 30) return "Orange";
    // above 30, at most 90
    if (t > 30 && t <= 90) return "Red";
    // no rule matched
    return "Invalid";
  }
};
