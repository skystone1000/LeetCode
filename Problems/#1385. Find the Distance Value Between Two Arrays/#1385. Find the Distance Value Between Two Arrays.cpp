// ========================================================================
// 1385. Find the Distance Value Between Two Arrays
// Difficulty: Easy
// Tags: Array, Two Pointers, Binary Search, Sorting
// URL:
// https://leetcode.com/problems/find-the-distance-value-between-two-arrays/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ========================================================================

// ------------------------------------------------------------------------
// Approach 1 of 2: Check Every Pair
// Time: O(n · m) Space: O(1)
// ------------------------------------------------------------------------
class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        int count = 0;
        for (int x : arr1) {
            // look for a value within d of x
            bool close = false;
            for (int y : arr2) {
                if (abs(x - y) <= d) {
                    close = true;
                    break;
                }
            }
            // nothing close: x counts
            if (!close) count++;
        }
        return count;
    }
};

// ------------------------------------------------------------------------
// Approach 2 of 2: Sort, Then Binary Search (optimal)
// Time: O((n + m) log m) Space: O(1)
// ------------------------------------------------------------------------
class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        // sort once, so we can binary search
        sort(arr2.begin(), arr2.end());
        int count = 0;
        for (int x : arr1) {
            // find the first value >= x - d
            int lo = 0, hi = arr2.size() - 1;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (arr2[mid] >= x - d) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            // even that one is too far: x counts
            if (abs(arr2[lo] - x) > d) count++;
        }
        return count;
    }
};

// ------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------
class Solution {
public:
  int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
    sort(arr2.begin(), arr2.end());
    int count = 0;
    for (int x : arr1) {
      // first value >= x - d
      int lo = 0, hi = arr2.size() - 1;
      while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (arr2[mid] >= x - d) hi = mid;
        else lo = mid + 1;
      }
      // too far: x counts
      if (abs(arr2[lo] - x) > d) count++;
    }
    return count;
  }
};
