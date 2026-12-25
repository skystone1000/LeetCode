// ===================================================================
// 672. Bulb Switcher II
// Difficulty: Medium
// Tags: Math, Bit Manipulation, Depth-First Search, Breadth-First
// Search
// URL: https://leetcode.com/problems/bulb-switcher-ii/
// 3 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===================================================================

// -------------------------------------------------------------------
// Approach 1 of 3: Simulate Press by Press
// Time: O(presses · n) Space: O(n)
// -------------------------------------------------------------------
class Solution {
public:
    int flipLights(int n, int presses) {
        // every status reachable so far
        set<vector<int>> seen = {vector<int>(n, 1)};
        for (int p = 0; p < presses; p++) {
            set<vector<int>> next;
            for (const vector<int>& state : seen) {
                // try each of the four buttons
                for (int button = 0; button < 4; button++) {
                    vector<int> bulbs = state;
                    for (int j = 1; j <= n; j++) {
                        if (flips(button, j)) {
                            bulbs[j - 1] = 1 - bulbs[j - 1];
                        }
                    }
                    next.insert(bulbs);
                }
            }
            seen = next;
        }
        return seen.size();
    }

    bool flips(int button, int j) {
        // does this button flip bulb j?
        if (button == 0) return true;
        if (button == 1) return j % 2 == 0;
        if (button == 2) return j % 2 == 1;
        return j % 3 == 1;
    }
};

// -------------------------------------------------------------------
// Approach 2 of 3: Try Every Button Parity
// Time: O(1) Space: O(1)
// -------------------------------------------------------------------
class Solution {
public:
    int flipLights(int n, int presses) {
        // the first three bulbs decide the rest
        int m = min(n, 3);
        set<vector<int>> seen;
        // bit b: button b pressed an odd count
        for (int mask = 0; mask < 16; mask++) {
            int used = 0;
            for (int b = 0; b < 4; b++) {
                if (mask & (1 << b)) used++;
            }
            // leftover presses must cancel in pairs
            if (used > presses || (presses - used) % 2 == 1) continue;
            vector<int> bulbs(m, 1);
            for (int button = 0; button < 4; button++) {
                if (!(mask & (1 << button))) continue;
                for (int j = 1; j <= m; j++) {
                    if (flips(button, j)) {
                        bulbs[j - 1] = 1 - bulbs[j - 1];
                    }
                }
            }
            seen.insert(bulbs);
        }
        return seen.size();
    }

    bool flips(int button, int j) {
        // does this button flip bulb j?
        if (button == 0) return true;
        if (button == 1) return j % 2 == 0;
        if (button == 2) return j % 2 == 1;
        return j % 3 == 1;
    }
};

// -------------------------------------------------------------------
// Approach 3 of 3: Count by Cases (optimal)
// Time: O(1) Space: O(1)
// -------------------------------------------------------------------
class Solution {
public:
    int flipLights(int n, int presses) {
        // no press: one status
        if (presses == 0) return 1;
        // one bulb: on or off
        if (n == 1) return 2;
        // two bulbs: 3, else 4
        if (n == 2) {
            if (presses == 1) return 3;
            return 4;
        }
        // 3+ bulbs: first 3 decide
        if (presses == 1) return 4;
        // all but button 4 alone
        if (presses == 2) return 7;
        return 8;
    }
};

// -------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -------------------------------------------------------------------
class Solution {
public:
  int flipLights(int n, int p) {
    // no press: one status
    if (p == 0) return 1;
    // one bulb: on or off
    if (n == 1) return 2;
    // two bulbs: 3 or 4
    if (n == 2 && p == 1) return 3;
    if (n == 2) return 4;
    // first 3 bulbs decide all
    if (p == 1) return 4;
    // all but button 4 alone
    if (p == 2) return 7;
    return 8;
  }
};
