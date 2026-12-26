// ======================================================
// 3842. Toggle Light Bulbs
// Difficulty: Easy
// Tags: Array, Hash Table, Sorting, Simulation
// URL: https://leetcode.com/problems/toggle-light-bulbs/
// 3 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// ======================================================

// ------------------------------------------------------
// Approach 1 of 3: Count Each Bulb
// Time: O(d · n) Space: O(1)
// ------------------------------------------------------
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> result;
        // try every bulb in order
        for (int b = 1; b <= 100; b++) {
            int count = 0;
            for (int x : bulbs) {
                if (x == b) count++;
            }
            // an odd count leaves it on
            if (count % 2 == 1) result.push_back(b);
        }
        return result;
    }
};

// ------------------------------------------------------
// Approach 2 of 3: Sort and Count Runs
// Time: O(n log n) Space: O(n)
// ------------------------------------------------------
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        // equal numbers end up side by side
        vector<int> s = bulbs;
        sort(s.begin(), s.end());
        vector<int> result;
        int n = s.size();
        int i = 0;
        while (i < n) {
            // j moves past this run of equal numbers
            int j = i;
            while (j < n && s[j] == s[i]) j++;
            // an odd run leaves the bulb on
            if ((j - i) % 2 == 1) result.push_back(s[i]);
            i = j;
        }
        return result;
    }
};

// ------------------------------------------------------
// Approach 3 of 3: Flip a Switch per Bulb (optimal)
// Time: O(n + d) Space: O(d)
// ------------------------------------------------------
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        // on[b] is true while bulb b is lit
        vector<bool> on(101, false);
        for (int b : bulbs) {
            on[b] = !on[b];
        }
        // read the lit bulbs in order
        vector<int> result;
        for (int b = 1; b <= 100; b++) {
            if (on[b]) result.push_back(b);
        }
        return result;
    }
};

// ------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------
class Solution {
public:
  vector<int> toggleLightBulbs(vector<int>& b) {
    // on[x]: is bulb x lit?
    vector<bool> on(101);
    // flip each bulb named
    for (int x : b) on[x] = !on[x];
    // collect lit bulbs in order
    vector<int> r;
    for (int x = 1; x <= 100; x++)
      if (on[x]) r.push_back(x);
    return r;
  }
};
