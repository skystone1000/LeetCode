// ========================================================================
// 4. Median of Two Sorted Arrays
// Difficulty: Hard
// Tags: Array, Binary Search, Divide and Conquer
// URL: https://leetcode.com/problems/median-of-two-sorted-arrays/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ========================================================================

// ------------------------------------------------------------------------
// Approach 1 of 2: Merge, Then Take the Middle
// Time: O(m + n) Space: O(m + n)
// ------------------------------------------------------------------------
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        vector<int> merged;
        int i = 0;
        int j = 0;
        // take the smaller front number each time
        while (i < m && j < n) {
            if (nums1[i] <= nums2[j]) {
                merged.push_back(nums1[i]);
                i++;
            } else {
                merged.push_back(nums2[j]);
                j++;
            }
        }
        // one array ran out: copy the other
        while (i < m) {
            merged.push_back(nums1[i]);
            i++;
        }
        while (j < n) {
            merged.push_back(nums2[j]);
            j++;
        }
        // the middle of the merged array
        int mid = (m + n) / 2;
        if ((m + n) % 2 == 1) {
            return merged[mid];
        }
        return (merged[mid - 1] + merged[mid]) / 2.0;
    }
};

// ------------------------------------------------------------------------
// Approach 2 of 2: Binary Search the Cut (optimal)
// Time: O(log min(m, n)) Space: O(1)
// ------------------------------------------------------------------------
class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        // binary search the shorter array
        if (nums1.size() > nums2.size()) {
            swap(nums1, nums2);
        }
        int m = nums1.size();
        int n = nums2.size();
        // how many numbers sit left of the cut
        int half = (m + n + 1) / 2;
        int lo = 0;
        int hi = m;
        while (lo <= hi) {
            // take i from nums1 and j from nums2
            int i = (lo + hi) / 2;
            int j = half - i;
            // a missing neighbour counts as -inf or +inf
            int left1 = INT_MIN;
            if (i > 0) {
                left1 = nums1[i - 1];
            }
            int right1 = INT_MAX;
            if (i < m) {
                right1 = nums1[i];
            }
            int left2 = INT_MIN;
            if (j > 0) {
                left2 = nums2[j - 1];
            }
            int right2 = INT_MAX;
            if (j < n) {
                right2 = nums2[j];
            }
            if (left1 > right2) {
                // too many from nums1: move the cut left
                hi = i - 1;
            } else if (left2 > right1) {
                // too few from nums1: move the cut right
                lo = i + 1;
            } else if ((m + n) % 2 == 1) {
                // odd: the median is the biggest left number
                return max(left1, left2);
            } else {
                // even: average the two middle numbers
                return (max(left1, left2) + min(right1, right2)) / 2.0;
            }
        }
        return 0.0;
    }
};

// ------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ------------------------------------------------------------------------
class Solution {
public:
  double findMedianSortedArrays(vector<int>& a, vector<int>& b) {
    // search the shorter array
    if (a.size() > b.size()) swap(a, b);
    int m = a.size(), n = b.size();
    int half = (m + n + 1) / 2, lo = 0, hi = m;
    while (lo <= hi) {
      int i = (lo + hi) / 2, j = half - i;
      int l1 = i > 0 ? a[i - 1] : INT_MIN;
      int r1 = i < m ? a[i] : INT_MAX;
      int l2 = j > 0 ? b[j - 1] : INT_MIN;
      int r2 = j < n ? b[j] : INT_MAX;
      if (l1 > r2) hi = i - 1;
      else if (l2 > r1) lo = i + 1;
      else if ((m + n) % 2 == 1) return max(l1, l2);
      else return (max(l1, l2) + min(r1, r2)) / 2.0;
    }
    return 0;
  }
};
