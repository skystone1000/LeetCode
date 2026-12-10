// ============================================================================================
// 3041. Maximize Consecutive Elements in an Array After Modification
// Difficulty: Hard
// Tags: Array, Dynamic Programming, Sorting
// URL:
// https://leetcode.com/problems/maximize-consecutive-elements-in-an-array-after-modification/
// 4 approaches, brute force -> optimal. Each block below is a complete class Solution: paste
// ONE of them into LeetCode.
// ============================================================================================

// --------------------------------------------------------------------------------------------
// Approach 1 of 4: Try Every Earlier Number
// Time: O(2ⁿ) Space: O(n)
// --------------------------------------------------------------------------------------------
class Solution {
    public int maxSelectedElements(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        int best = 0;
        // every element can end the run,
        // kept as it is or raised by 1
        for (int i = 0; i < n; i++) {
            for (int raised = 0; raised <= 1; raised++) {
                best = Math.max(best, longest(nums, i, raised));
            }
        }
        return best;
    }

    // longest run that ends on nums[i] + raised,
    // using only nums[0..i]
    private int longest(int[] nums, int i, int raised) {
        int value = nums[i] + raised;
        // the element alone is a run of 1
        int result = 1;
        // an earlier element must land on value - 1
        for (int j = 0; j < i; j++) {
            for (int raisedJ = 0; raisedJ <= 1; raisedJ++) {
                if (nums[j] + raisedJ == value - 1) {
                    result = Math.max(result, 1 + longest(nums, j, raisedJ));
                }
            }
        }
        return result;
    }
}

// --------------------------------------------------------------------------------------------
// Approach 2 of 4: Remember Every Answer
// Time: O(n²) Space: O(n)
// --------------------------------------------------------------------------------------------
class Solution {
    public int maxSelectedElements(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        // memo[i][raised] is -1 until it is solved
        int[][] memo = new int[n][2];
        for (int i = 0; i < n; i++) {
            memo[i][0] = -1;
            memo[i][1] = -1;
        }
        int best = 0;
        // every element can end the run,
        // kept as it is or raised by 1
        for (int i = 0; i < n; i++) {
            for (int raised = 0; raised <= 1; raised++) {
                best = Math.max(best, longest(nums, i, raised, memo));
            }
        }
        return best;
    }

    // longest run that ends on nums[i] + raised,
    // using only nums[0..i]
    private int longest(int[] nums, int i, int raised, int[][] memo) {
        // solved already? return the stored answer
        if (memo[i][raised] != -1) {
            return memo[i][raised];
        }
        int value = nums[i] + raised;
        // the element alone is a run of 1
        int result = 1;
        // an earlier element must land on value - 1
        for (int j = 0; j < i; j++) {
            for (int raisedJ = 0; raisedJ <= 1; raisedJ++) {
                if (nums[j] + raisedJ == value - 1) {
                    result = Math.max(result, 1 + longest(nums, j, raisedJ, memo));
                }
            }
        }
        // store the answer before returning it
        memo[i][raised] = result;
        return result;
    }
}

// --------------------------------------------------------------------------------------------
// Approach 3 of 4: Fill the Table
// Time: O(n²) Space: O(n)
// --------------------------------------------------------------------------------------------
class Solution {
    public int maxSelectedElements(int[] nums) {
        Arrays.sort(nums);
        int n = nums.length;
        // t[i][raised]: longest run that ends on
        // nums[i] + raised, using only nums[0..i]
        // every cell starts at 1, the element alone
        int[][] t = new int[n][2];
        for (int i = 0; i < n; i++) {
            t[i][0] = 1;
            t[i][1] = 1;
        }
        int best = 0;
        for (int i = 0; i < n; i++) {
            for (int raised = 0; raised <= 1; raised++) {
                int value = nums[i] + raised;
                // an earlier cell must end on value - 1
                for (int j = 0; j < i; j++) {
                    for (int raisedJ = 0; raisedJ <= 1; raisedJ++) {
                        if (nums[j] + raisedJ == value - 1) {
                            t[i][raised] = Math.max(t[i][raised], t[j][raisedJ] + 1);
                        }
                    }
                }
                best = Math.max(best, t[i][raised]);
            }
        }
        return best;
    }
}

// --------------------------------------------------------------------------------------------
// Approach 4 of 4: One Count per Value (optimal)
// Time: O(n log n) Space: O(n)
// --------------------------------------------------------------------------------------------
class Solution {
    public int maxSelectedElements(int[] nums) {
        Arrays.sort(nums);
        // best[v]: longest run ending on value v
        HashMap<Integer, Integer> best = new HashMap<>();
        int answer = 0;
        for (int x : nums) {
            // raise x to x + 1 first,
            // so it only extends runs made before it
            int raisedRun = Math.max(best.getOrDefault(x + 1, 0), best.getOrDefault(x, 0) + 1);
            best.put(x + 1, raisedRun);
            // then keep x as it is
            int keptRun = Math.max(best.getOrDefault(x, 0), best.getOrDefault(x - 1, 0) + 1);
            best.put(x, keptRun);
            answer = Math.max(answer, Math.max(keptRun, raisedRun));
        }
        return answer;
    }
}
