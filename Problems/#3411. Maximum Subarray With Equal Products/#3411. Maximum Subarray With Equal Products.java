// ==============================================================
// 3411. Maximum Subarray With Equal Products
// Difficulty: Easy
// Tags: Array, Math, Sliding Window, Enumeration, Number Theory
// URL:
// https://leetcode.com/problems/maximum-subarray-with-equal-products/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ==============================================================

// --------------------------------------------------------------
// Approach 1 of 2: Check Every Subarray
// Time: O(n²) Space: O(1)
// --------------------------------------------------------------
class Solution {
    public int maxLength(int[] nums) {
        int n = nums.length;
        int best = 0;
        // try every start i
        for (int i = 0; i < n; i++) {
            int prod = 1;
            int curGcd = 0;
            int curLcm = 1;
            // grow the subarray to end at j
            for (int j = i; j < n; j++) {
                prod *= nums[j];
                curGcd = gcd(curGcd, nums[j]);
                curLcm = curLcm / gcd(curLcm, nums[j]) * nums[j];
                // lcm times gcd is at most 25200
                if (prod > 25200) {
                    break;
                }
                if (prod == curLcm * curGcd) {
                    best = Math.max(best, j - i + 1);
                }
            }
        }
        return best;
    }

    private int gcd(int a, int b) {
        while (b != 0) {
            int t = a % b;
            a = b;
            b = t;
        }
        return a;
    }
}

// --------------------------------------------------------------
// Approach 2 of 2: Coprime Sliding Window (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------------------------
class Solution {
    public int maxLength(int[] nums) {
        int[] primes = {2, 3, 5, 7};
        // last index where each prime showed up
        int[] last = {-1, -1, -1, -1};
        // any two numbers always pass
        int best = 2;
        int left = 0;
        for (int right = 0; right < nums.length; right++) {
            for (int k = 0; k < 4; k++) {
                if (nums[right] % primes[k] == 0) {
                    // start after its old use
                    left = Math.max(left, last[k] + 1);
                    last[k] = right;
                }
            }
            best = Math.max(best, right - left + 1);
        }
        return best;
    }
}
