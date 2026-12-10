// ==============================================================================
// 4. Median of Two Sorted Arrays
// Difficulty: Hard
// Tags: Array, Binary Search, Divide and Conquer
// URL: https://leetcode.com/problems/median-of-two-sorted-arrays/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ==============================================================================

// ------------------------------------------------------------------------------
// Approach 1 of 2: Merge, Then Take the Middle
// Time: O(m + n) Space: O(m + n)
// ------------------------------------------------------------------------------
class Solution {
    public double findMedianSortedArrays(int[] nums1, int[] nums2) {
        int m = nums1.length;
        int n = nums2.length;
        int[] merged = new int[m + n];
        int i = 0;
        int j = 0;
        int k = 0;
        // take the smaller front number each time
        while (i < m && j < n) {
            if (nums1[i] <= nums2[j]) {
                merged[k] = nums1[i];
                i++;
            } else {
                merged[k] = nums2[j];
                j++;
            }
            k++;
        }
        // one array ran out: copy the other
        while (i < m) {
            merged[k] = nums1[i];
            i++;
            k++;
        }
        while (j < n) {
            merged[k] = nums2[j];
            j++;
            k++;
        }
        // the middle of the merged array
        int mid = (m + n) / 2;
        if ((m + n) % 2 == 1) {
            return merged[mid];
        }
        return (merged[mid - 1] + merged[mid]) / 2.0;
    }
}

// ------------------------------------------------------------------------------
// Approach 2 of 2: Binary Search the Cut (optimal)
// Time: O(log min(m, n)) Space: O(1)
// ------------------------------------------------------------------------------
class Solution {
    public double findMedianSortedArrays(int[] nums1, int[] nums2) {
        // binary search the shorter array
        if (nums1.length > nums2.length) {
            int[] shorter = nums2;
            nums2 = nums1;
            nums1 = shorter;
        }
        int m = nums1.length;
        int n = nums2.length;
        // how many numbers sit left of the cut
        int half = (m + n + 1) / 2;
        int lo = 0;
        int hi = m;
        while (lo <= hi) {
            // take i from nums1 and j from nums2
            int i = (lo + hi) / 2;
            int j = half - i;
            // a missing neighbour counts as -inf or +inf
            int left1 = Integer.MIN_VALUE;
            if (i > 0) {
                left1 = nums1[i - 1];
            }
            int right1 = Integer.MAX_VALUE;
            if (i < m) {
                right1 = nums1[i];
            }
            int left2 = Integer.MIN_VALUE;
            if (j > 0) {
                left2 = nums2[j - 1];
            }
            int right2 = Integer.MAX_VALUE;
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
                return Math.max(left1, left2);
            } else {
                // even: average the two middle numbers
                return (Math.max(left1, left2) + Math.min(right1, right2)) / 2.0;
            }
        }
        return 0.0;
    }
}
