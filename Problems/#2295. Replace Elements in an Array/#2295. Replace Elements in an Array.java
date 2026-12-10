// ===========================================================
// 2295. Replace Elements in an Array
// Difficulty: Medium
// Tags: Array, Hash Table, Simulation
// URL:
// https://leetcode.com/problems/replace-elements-in-an-array/
// 2 approaches, brute force -> optimal. Each block below is a
// complete class Solution: paste ONE of them into LeetCode.
// ===========================================================

// -----------------------------------------------------------
// Approach 1 of 2: Brute Force
// Time: O(n·m) Space: O(1)
// -----------------------------------------------------------
class Solution {
    public int[] arrayChange(int[] nums, int[][] operations) {
        int n = nums.length;
        for (int[] op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            // scan for the old value
            for (int i = 0; i < n; i++) {
                if (nums[i] == oldVal) {
                    nums[i] = newVal;
                    // values are distinct, so stop
                    break;
                }
            }
        }
        return nums;
    }
}

// -----------------------------------------------------------
// Approach 2 of 2: Value-to-Index Hash Map (optimal)
// Time: O(n + m) Space: O(n)
// -----------------------------------------------------------
class Solution {
    public int[] arrayChange(int[] nums, int[][] operations) {
        // where each value sits
        Map<Integer, Integer> pos = new HashMap<>();
        for (int i = 0; i < nums.length; i++) {
            pos.put(nums[i], i);
        }
        for (int[] op : operations) {
            int oldVal = op[0];
            int newVal = op[1];
            // jump straight to the old value
            int i = pos.get(oldVal);
            nums[i] = newVal;
            // the new value now lives there
            pos.remove(oldVal);
            pos.put(newVal, i);
        }
        return nums;
    }
}
