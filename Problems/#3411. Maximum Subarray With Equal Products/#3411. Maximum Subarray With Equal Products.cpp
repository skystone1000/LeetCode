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
public:
    int maxLength(vector<int>& nums) {
        int n = nums.size();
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
                    best = max(best, j - i + 1);
                }
            }
        }
        return best;
    }
};

// --------------------------------------------------------------
// Approach 2 of 2: Coprime Sliding Window (optimal)
// Time: O(n) Space: O(1)
// --------------------------------------------------------------
class Solution {
public:
    int maxLength(vector<int>& nums) {
        int primes[4] = {2, 3, 5, 7};
        // last index where each prime showed up
        int last[4] = {-1, -1, -1, -1};
        // any two numbers always pass
        int best = 2;
        int left = 0;
        for (int right = 0; right < nums.size(); right++) {
            for (int k = 0; k < 4; k++) {
                if (nums[right] % primes[k] == 0) {
                    // start after its old use
                    left = max(left, last[k] + 1);
                    last[k] = right;
                }
            }
            best = max(best, right - left + 1);
        }
        return best;
    }
};

// --------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// --------------------------------------------------------------
class Solution {
public:
  int maxLength(vector<int>& nums) {
    int p[4] = {2, 3, 5, 7};
    // last index of each prime
    int last[4] = {-1, -1, -1, -1};
    int L = 0, best = 2;
    for (int R = 0; R < nums.size(); R++) {
      for (int k = 0; k < 4; k++) {
        if (nums[R] % p[k] != 0) continue;
        // start after its old use
        L = max(L, last[k] + 1);
        last[k] = R;
      }
      best = max(best, R - L + 1);
    }
    return best;
  }
};
