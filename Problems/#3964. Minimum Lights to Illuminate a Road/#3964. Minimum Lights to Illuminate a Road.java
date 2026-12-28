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
    public int minLights(int[] lights) {
        int n = lights.length;
        boolean[] lit = new boolean[n];
        // paint every bulb's range one spot at a time
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                int lo = Math.max(0, i - v);
                int hi = Math.min(n - 1, i + v);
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
}

// ----------------------------------------------------------
// Approach 2 of 2: Difference Array and Greedy (optimal)
// Time: O(n) Space: O(n)
// ----------------------------------------------------------
class Solution {
    public int minLights(int[] lights) {
        int n = lights.length;
        // +1 at a range start, -1 after its end
        int[] diff = new int[n + 1];
        for (int i = 0; i < n; i++) {
            int v = lights[i];
            if (v > 0) {
                diff[Math.max(0, i - v)] += 1;
                diff[Math.min(n - 1, i + v) + 1] -= 1;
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
}
