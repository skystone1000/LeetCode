// =========================================================
// 462. Minimum Moves to Equal Array Elements II
// Difficulty: Medium
// Tags: Array, Math, Sorting
// URL:
// https://leetcode.com/problems/minimum-moves-to-equal-array-elements-ii/
// 3 approaches, brute force -> optimal. Each block below is
// a complete class Solution: paste ONE of them into
// LeetCode.
// =========================================================

// ---------------------------------------------------------
// Approach 1 of 3: Try Every Target
// Time: O(n²) Space: O(1)
// ---------------------------------------------------------
class Solution {
    public int minMoves2(int[] nums) {
        long best = Long.MAX_VALUE;
        // try every value as the target
        for (int target : nums) {
            // a bad target can pass 32 bits
            long cost = 0;
            for (int x : nums) {
                cost += Math.abs((long) x - target);
            }
            best = Math.min(best, cost);
        }
        return (int) best;
    }
}

// ---------------------------------------------------------
// Approach 2 of 3: Sort, Then Take the Median
// Time: O(n log n) Space: O(1)
// ---------------------------------------------------------
class Solution {
    public int minMoves2(int[] nums) {
        Arrays.sort(nums);
        // the middle value is the target
        int median = nums[nums.length / 2];
        // every value walks to it
        int moves = 0;
        for (int x : nums) {
            moves += Math.abs(x - median);
        }
        return moves;
    }
}

// ---------------------------------------------------------
// Approach 3 of 3: Quickselect the Median (optimal)
// Time: O(n) average Space: O(1)
// ---------------------------------------------------------
class Solution {
    public int minMoves2(int[] nums) {
        // the median sits at index k once sorted
        int k = nums.length / 2;
        int lo = 0;
        int hi = nums.length - 1;
        Random rng = new Random();
        while (true) {
            int pivot = nums[lo + rng.nextInt(hi - lo + 1)];
            // split into less, equal, greater
            int lt = lo;
            int i = lo;
            int gt = hi;
            while (i <= gt) {
                if (nums[i] < pivot) {
                    swap(nums, lt, i);
                    lt++;
                    i++;
                } else if (nums[i] > pivot) {
                    swap(nums, i, gt);
                    gt--;
                } else {
                    i++;
                }
            }
            // keep only the part holding k
            if (k < lt) {
                hi = lt - 1;
            } else if (k > gt) {
                lo = gt + 1;
            } else {
                break;
            }
        }
        int median = nums[k];
        // every value walks to it
        int moves = 0;
        for (int x : nums) {
            moves += Math.abs(x - median);
        }
        return moves;
    }

    private void swap(int[] nums, int a, int b) {
        int temp = nums[a];
        nums[a] = nums[b];
        nums[b] = temp;
    }
}
