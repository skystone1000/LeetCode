// ======================================================
// 1352. Product of the Last K Numbers
// Difficulty: Medium
// Tags: Array, Math, Design, Data Stream, Prefix Sum
// URL:
// https://leetcode.com/problems/product-of-the-last-k-numbers/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// ======================================================

// ------------------------------------------------------
// Approach 1 of 2: Multiply the Last K
// Time: O(k) per query Space: O(n)
// ------------------------------------------------------
class ProductOfNumbers {
    // every number added so far
    private List<Integer> nums = new ArrayList<>();

    public ProductOfNumbers() {
    }

    public void add(int num) {
        nums.add(num);
    }

    public int getProduct(int k) {
        int n = nums.size();
        int product = 1;
        // multiply the last k numbers
        for (int i = n - k; i < n; i++) {
            product *= nums.get(i);
        }
        return product;
    }
}

// ------------------------------------------------------
// Approach 2 of 2: Prefix Products with Reset (optimal)
// Time: O(1) per call Space: O(n)
// ------------------------------------------------------
class ProductOfNumbers {
    // running products since the last zero
    private List<Integer> prefix = new ArrayList<>();

    public ProductOfNumbers() {
        prefix.add(1);
    }

    public void add(int num) {
        if (num == 0) {
            // a zero wipes out every product
            prefix.clear();
            prefix.add(1);
        } else {
            int last = prefix.get(prefix.size() - 1);
            prefix.add(last * num);
        }
    }

    public int getProduct(int k) {
        int n = prefix.size();
        // the last k numbers include a zero
        if (k >= n) {
            return 0;
        }
        return prefix.get(n - 1) / prefix.get(n - 1 - k);
    }
}
