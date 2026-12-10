// ================================================================================
// 3947. Maximum Number of Items From Sale II
// Difficulty: Medium
// Tags: Array, Greedy, Sorting, Heap (Priority Queue)
// URL: https://leetcode.com/problems/maximum-number-of-items-from-sale-ii/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ================================================================================

// --------------------------------------------------------------------------------
// Approach 1 of 2: Buy One Copy at a Time
// Time: O(n² + budget / cheapest) Space: O(n)
// --------------------------------------------------------------------------------
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        // sort the items by price, cheapest first
        sort(items.begin(), items.end(), [](auto& a, auto& b) {
            return a[1] < b[1];
        });
        long long cheapest = items[0][1];
        // gain[i]: other items whose factor item i divides
        vector<int> gain(n, 0);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j != i && items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        long long money = budget;
        long long total = 0;
        for (int i = 0; i < n; i++) {
            long long price = items[i][1];
            // a double must cost less than 2 cheap copies
            if (price >= 2 * cheapest) {
                break;
            }
            // buy its copies worth 2, one at a time
            int left = gain[i];
            while (left > 0 && price <= money) {
                money -= price;
                total += 2;
                left--;
            }
        }
        // other copies are worth 1: buy the cheapest
        total += money / cheapest;
        return (int) total;
    }
};

// --------------------------------------------------------------------------------
// Approach 2 of 2: Buy Whole Batches (optimal)
// Time: O(n log n) Space: O(n)
// --------------------------------------------------------------------------------
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        // sort the items by price, cheapest first
        sort(items.begin(), items.end(), [](auto& a, auto& b) {
            return a[1] < b[1];
        });
        long long cheapest = items[0][1];
        // count[f]: how many items have factor f
        vector<int> count(n + 1, 0);
        for (auto& item : items) {
            count[item[0]]++;
        }
        // multiples[f]: items whose factor f divides
        vector<int> multiples(n + 1, 0);
        for (int f = 1; f <= n; f++) {
            if (count[f] > 0) {
                for (int m = f; m <= n; m += f) {
                    multiples[f] += count[m];
                }
            }
        }
        long long money = budget;
        long long total = 0;
        for (auto& item : items) {
            long long price = item[1];
            // a double must cost less than 2 cheap copies
            if (price >= 2 * cheapest) {
                break;
            }
            // gain: every multiple except the item itself
            long long gain = multiples[item[0]] - 1;
            // buy the whole batch, or what money allows
            long long take = min(gain, money / price);
            money -= take * price;
            total += 2 * take;
        }
        // other copies are worth 1: buy the cheapest
        total += money / cheapest;
        return (int) total;
    }
};

// --------------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------------------------
class Solution {
public:
  int maximumSaleItems(vector<vector<int>>& items, int budget) {
    int n = items.size();
    sort(items.begin(), items.end(), [](auto& a, auto& b) { return a[1] < b[1]; });
    long long cheap = items[0][1], money = budget, total = 0;
    vector<long long> cnt(n + 1), mult(n + 1);
    for (auto& it : items) cnt[it[0]]++;
    // mult[f]: items whose factor f divides
    for (int f = 1; f <= n; f++)
      for (int m = f; m <= n; m += f) mult[f] += cnt[m];
    for (auto& it : items) {
      if (it[1] >= 2 * cheap) break;
      // doubles: one per other multiple, as money allows
      long long take = min(mult[it[0]] - 1, money / it[1]);
      money -= take * it[1];
      total += 2 * take;
    }
    return total + money / cheap;
  }
};
