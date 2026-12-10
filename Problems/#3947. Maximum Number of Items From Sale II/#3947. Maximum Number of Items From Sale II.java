// ===============================================================
// 3947. Maximum Number of Items From Sale II
// Difficulty: Medium
// Tags: Array, Greedy, Sorting, Heap (Priority Queue)
// URL:
// https://leetcode.com/problems/maximum-number-of-items-from-sale-ii/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===============================================================

// ---------------------------------------------------------------
// Approach 1 of 2: Buy One Copy at a Time
// Time: O(n² + budget / cheapest) Space: O(n)
// ---------------------------------------------------------------
class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        // sort the items by price, cheapest first
        Arrays.sort(items, (a, b) -> Integer.compare(a[1], b[1]));
        long cheapest = items[0][1];
        // gain[i]: other items whose factor item i divides
        int[] gain = new int[n];
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (j != i && items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        long money = budget;
        long total = 0;
        for (int i = 0; i < n; i++) {
            long price = items[i][1];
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
}

// ---------------------------------------------------------------
// Approach 2 of 2: Buy Whole Batches (optimal)
// Time: O(n log n) Space: O(n)
// ---------------------------------------------------------------
class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        // sort the items by price, cheapest first
        Arrays.sort(items, (a, b) -> Integer.compare(a[1], b[1]));
        long cheapest = items[0][1];
        // count[f]: how many items have factor f
        int[] count = new int[n + 1];
        for (int[] item : items) {
            count[item[0]]++;
        }
        // multiples[f]: items whose factor f divides
        int[] multiples = new int[n + 1];
        for (int f = 1; f <= n; f++) {
            if (count[f] > 0) {
                for (int m = f; m <= n; m += f) {
                    multiples[f] += count[m];
                }
            }
        }
        long money = budget;
        long total = 0;
        for (int[] item : items) {
            long price = item[1];
            // a double must cost less than 2 cheap copies
            if (price >= 2 * cheapest) {
                break;
            }
            // gain: every multiple except the item itself
            long gain = multiples[item[0]] - 1;
            // buy the whole batch, or what money allows
            long take = Math.min(gain, money / price);
            money -= take * price;
            total += 2 * take;
        }
        // other copies are worth 1: buy the cheapest
        total += money / cheapest;
        return (int) total;
    }
}
