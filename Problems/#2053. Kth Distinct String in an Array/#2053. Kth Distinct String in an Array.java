// ====================================================
// 2053. Kth Distinct String in an Array
// Difficulty: Easy
// Tags: Array, Hash Table, String, Counting
// URL:
// https://leetcode.com/problems/kth-distinct-string-in-an-array/
// 2 approaches, brute force -> optimal. Each block
// below is a complete class Solution: paste ONE of
// them into LeetCode.
// ====================================================

// ----------------------------------------------------
// Approach 1 of 2: Recount Every String
// Time: O(n^2 · m) Space: O(1)
// ----------------------------------------------------
class Solution {
    public String kthDistinct(String[] arr, int k) {
        int n = arr.length;
        for (int i = 0; i < n; i++) {
            // count the copies of arr[i]
            int count = 0;
            for (int j = 0; j < n; j++) {
                if (arr[j].equals(arr[i])) count++;
            }
            // a distinct one lowers k
            if (count == 1) {
                k--;
                if (k == 0) return arr[i];
            }
        }
        // too few distinct strings
        return "";
    }
}

// ----------------------------------------------------
// Approach 2 of 2: Count Once, Then Walk (optimal)
// Time: O(n · m) Space: O(n · m)
// ----------------------------------------------------
class Solution {
    public String kthDistinct(String[] arr, int k) {
        // count every string once
        Map<String, Integer> count = new HashMap<>();
        for (String s : arr) {
            count.put(s, count.getOrDefault(s, 0) + 1);
        }
        // then walk in the original order
        for (String s : arr) {
            // skip strings that repeat
            if (count.get(s) > 1) continue;
            // a distinct one lowers k
            k--;
            if (k == 0) return s;
        }
        // too few distinct strings
        return "";
    }
}
