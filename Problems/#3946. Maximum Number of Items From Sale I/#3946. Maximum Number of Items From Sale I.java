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
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        int cheapest = items[0][1];
        // gain[i]: copies from the first copy of item i,
        // itself plus every item whose factor it divides
        int[] gain = new int[n];
        for (int i = 0; i < n; i++) {
            cheapest = Math.min(cheapest, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        return most(items, gain, cheapest, n, budget);
    }

    // most copies from the first i items with b to spend
    private int most(int[][] items, int[] gain, int cheapest, int i, int b) {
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
            result = Math.max(result, bought);
        }
        return result;
    }
}

// ----------------------------------------------------------------------------------------
// Approach 2 of 3: Remember Every Answer
// Time: O(n² + n · budget) Space: O(n · budget)
// ----------------------------------------------------------------------------------------
class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        int cheapest = items[0][1];
        // gain[i]: copies from the first copy of item i,
        // itself plus every item whose factor it divides
        int[] gain = new int[n];
        for (int i = 0; i < n; i++) {
            cheapest = Math.min(cheapest, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        // memo[i][b] is -1 until it is solved
        int[][] memo = new int[n + 1][budget + 1];
        for (int[] row : memo) {
            Arrays.fill(row, -1);
        }
        return most(items, gain, cheapest, n, budget, memo);
    }

    // most copies from the first i items with b to spend
    private int most(int[][] items, int[] gain, int cheapest, int i, int b, int[][] memo) {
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
            result = Math.max(result, bought);
        }
        // store the answer before returning it
        memo[i][b] = result;
        return result;
    }
}

// ----------------------------------------------------------------------------------------
// Approach 3 of 3: Fill the Table (optimal)
// Time: O(n² + n · budget) Space: O(n · budget)
// ----------------------------------------------------------------------------------------
class Solution {
    public int maximumSaleItems(int[][] items, int budget) {
        int n = items.length;
        int cheapest = items[0][1];
        // gain[i]: copies from the first copy of item i,
        // itself plus every item whose factor it divides
        int[] gain = new int[n];
        for (int i = 0; i < n; i++) {
            cheapest = Math.min(cheapest, items[i][1]);
            for (int j = 0; j < n; j++) {
                if (items[j][0] % items[i][0] == 0) {
                    gain[i]++;
                }
            }
        }
        // t[i][b]: most copies from the first i items with b to spend
        int[][] t = new int[n + 1][budget + 1];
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
                    t[i][b] = Math.max(t[i][b], gain[i - 1] + t[i - 1][b - price]);
                }
            }
        }
        return t[n][budget];
    }
}
