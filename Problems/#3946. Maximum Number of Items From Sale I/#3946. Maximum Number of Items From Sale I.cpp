// ========================================================================================
// 3946. Maximum Number of Items From Sale I
// Difficulty: Medium
// Tags: Array, Dynamic Programming, Greedy
// URL: https://leetcode.com/problems/maximum-number-of-items-from-sale-i/
// 3 approaches, brute force -> optimal. Each block below is a complete class Solution:
// paste ONE of them into LeetCode.
// ========================================================================================

// ----------------------------------------------------------------------------------------
// Approach 1 of 3: Try Every Item
// Time: O(2ⁿ) Space: O(n)
// ----------------------------------------------------------------------------------------
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int cheapest = items[0][1];
        // gain[i]: copies from the first copy of item i,
        // itself plus every item whose factor it divides
        vector<int> gain(n, 0);
        for (int i = 0; i < n; i++) {
            cheapest = min(cheapest, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        return most(items, gain, cheapest, n, budget);
    }

    // most copies from the first i items with b to spend
    int most(vector<vector<int>>& items, vector<int>& gain,
             int cheapest, int i, int b) {
        // no items left: every extra copy is worth 1,
        // so spend all of b on the cheapest item
        if (i == 0) {
            return b / cheapest;
        }
        // skip item i - 1
        int result = most(items, gain, cheapest, i - 1, b);
        int price = items[i - 1][1];
        // or buy its first copy and keep the rest
        if (price <= b) {
            int bought = gain[i - 1] + most(items, gain, cheapest, i - 1, b - price);
            result = max(result, bought);
        }
        return result;
    }
};

// ----------------------------------------------------------------------------------------
// Approach 2 of 3: Remember Every Answer
// Time: O(n² + n · budget) Space: O(n · budget)
// ----------------------------------------------------------------------------------------
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int cheapest = items[0][1];
        // gain[i]: copies from the first copy of item i,
        // itself plus every item whose factor it divides
        vector<int> gain(n, 0);
        for (int i = 0; i < n; i++) {
            cheapest = min(cheapest, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        // memo[i][b] is -1 until it is solved
        vector<vector<int>> memo(n + 1, vector<int>(budget + 1, -1));
        return most(items, gain, cheapest, n, budget, memo);
    }

    // most copies from the first i items with b to spend
    int most(vector<vector<int>>& items, vector<int>& gain,
             int cheapest, int i, int b, vector<vector<int>>& memo) {
        // solved already? return the stored answer
        if (memo[i][b] != -1) {
            return memo[i][b];
        }
        // no items left: every extra copy is worth 1,
        // so spend all of b on the cheapest item
        if (i == 0) {
            return b / cheapest;
        }
        // skip item i - 1
        int result = most(items, gain, cheapest, i - 1, b, memo);
        int price = items[i - 1][1];
        // or buy its first copy and keep the rest
        if (price <= b) {
            int bought = gain[i - 1] + most(items, gain, cheapest, i - 1, b - price, memo);
            result = max(result, bought);
        }
        // store the answer before returning it
        memo[i][b] = result;
        return result;
    }
};

// ----------------------------------------------------------------------------------------
// Approach 3 of 3: Fill the Table (optimal)
// Time: O(n² + n · budget) Space: O(n · budget)
// ----------------------------------------------------------------------------------------
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        int cheapest = items[0][1];
        // gain[i]: copies from the first copy of item i,
        // itself plus every item whose factor it divides
        vector<int> gain(n, 0);
        for (int i = 0; i < n; i++) {
            cheapest = min(cheapest, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        // t[i][b]: most copies from the first i items with b to spend
        vector<vector<int>> t(n + 1, vector<int>(budget + 1, 0));
        // no items: spend all of b on the cheapest item
        for (int b = 0; b <= budget; b++) {
            t[0][b] = b / cheapest;
        }
        for (int i = 1; i <= n; i++) {
            int price = items[i - 1][1];
            for (int b = 0; b <= budget; b++) {
                // skip item i - 1
                t[i][b] = t[i - 1][b];
                // or buy its first copy and keep the rest
                if (price <= b) {
                    t[i][b] = max(t[i][b], gain[i - 1] + t[i - 1][b - price]);
                }
            }
        }
        return t[n][budget];
    }
};

// ----------------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ----------------------------------------------------------------------------------------
class Solution {
public:
  int maximumSaleItems(vector<vector<int>>& items, int budget) {
    int n = items.size(), cheap = items[0][1];
    for (auto& it : items) cheap = min(cheap, it[1]);
    // t[i][b]: most copies, first i items, b to spend
    vector<vector<int>> t(n + 1, vector<int>(budget + 1));
    for (int b = 0; b <= budget; b++) t[0][b] = b / cheap;
    for (int i = 1; i <= n; i++) {
      int f = items[i - 1][0], p = items[i - 1][1], gain = 0;
      // first copy: itself plus every multiple of f
      for (auto& it : items) if (it[0] % f == 0) gain++;
      for (int b = 0; b <= budget; b++) {
        t[i][b] = t[i - 1][b];
        if (p <= b) t[i][b] = max(t[i][b], gain + t[i - 1][b - p]);
      }
    }
    return t[n][budget];
  }
};
