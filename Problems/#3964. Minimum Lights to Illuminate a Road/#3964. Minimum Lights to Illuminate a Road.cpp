// ==========================================================
// 3964. Minimum Lights to Illuminate a Road
// Difficulty: Medium
// Tags: Array, Prefix Sum
// URL:
// https://leetcode.com/problems/minimum-lights-to-illuminate-a-road/
// 2 approaches, brute force -> optimal. Each block below is
// a complete class Solution: paste ONE of them into
// LeetCode.
// ==========================================================

// ----------------------------------------------------------
// Approach 1 of 2: Paint Every Range
// Time: O(n^2) Space: O(n)
// ----------------------------------------------------------
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<bool> lit(n, false);
        // paint every bulb's range one spot at a time
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                int lo = max(0, i - v);
                int hi = min(n - 1, i + v);
                for (int p = lo; p <= hi; p++) lit[p] = true;
            }
        }
        int count = 0;
        // last spot our new bulbs light
        int last = -1;
        for (int i = 0; i < n; i++) {
            if (!lit[i] && i > last) {
                // add a bulb at i + 1
                count++;
                last = i + 2;
            }
        }
        return count;
    }
};

// ----------------------------------------------------------
// Approach 2 of 2: Difference Array and Greedy (optimal)
// Time: O(n) Space: O(n)
// ----------------------------------------------------------
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        // +1 at a range start, -1 after its end
        vector<int> diff(n + 1, 0);
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                diff[max(0, i - v)] += 1;
                diff[min(n - 1, i + v) + 1] -= 1;
            }
        }
        int count = 0;
        int run = 0;
        // last spot our new bulbs light
        int last = -1;
        for (int i = 0; i < n; i++) {
            // run counts bulbs lighting spot i
            run += diff[i];
            if (run == 0 && i > last) {
                // add a bulb at i + 1
                count++;
                last = i + 2;
            }
        }
        return count;
    }
};

// ----------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------
class Solution {
public:
  int minLights(vector<int>& a) {
    int n = a.size(), run = 0, ans = 0, last = -1;
    // +1 where a range starts, -1 after it ends
    vector<int> d(n + 1);
    for (int i = 0; i < n; i++) if (a[i]) {
      d[max(0, i - a[i])]++;
      d[min(n - 1, i + a[i]) + 1]--;
    }
    for (int i = 0; i < n; i++) {
      run += d[i];
      // dark spot: a bulb at i + 1 lights to i + 2
      if (run == 0 && i > last) { ans++; last = i + 2; }
    }
    return ans;
  }
};
