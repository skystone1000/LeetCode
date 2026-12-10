// ===============================================
// 1352. Product of the Last K Numbers
// Difficulty: Medium
// Tags: Array, Math, Design, Data Stream, Prefix
// Sum
// URL:
// https://leetcode.com/problems/product-of-the-last-k-numbers/
// 2 approaches, brute force -> optimal. Each
// block below is a complete class Solution: paste
// ONE of them into LeetCode.
// ===============================================

// -----------------------------------------------
// Approach 1 of 2: Multiply the Last K
// Time: O(k) per query Space: O(n)
// -----------------------------------------------
class ProductOfNumbers {
public:
    // every number added so far
    vector<int> nums;

    ProductOfNumbers() {
    }

    void add(int num) {
        nums.push_back(num);
    }

    int getProduct(int k) {
        int n = nums.size();
        int product = 1;
        // multiply the last k numbers
        for (int i = n - k; i < n; i++) {
            product *= nums[i];
        }
        return product;
    }
};

// -----------------------------------------------
// Approach 2 of 2: Prefix Products with Reset
// (optimal)
// Time: O(1) per call Space: O(n)
// -----------------------------------------------
class ProductOfNumbers {
public:
    // running products since the last zero
    vector<int> prefix;
    ProductOfNumbers() {
        prefix.push_back(1);
    }

    void add(int num) {
        if (num == 0) {
            // a zero wipes out every product
            prefix.clear();
            prefix.push_back(1);
        } else {
            prefix.push_back(prefix.back() * num);
        }
    }

    int getProduct(int k) {
        int n = prefix.size();
        // the last k numbers include a zero
        if (k >= n) {
            return 0;
        }
        return prefix[n - 1] / prefix[n - 1 - k];
    }
};

// -----------------------------------------------
// Compact: the version shown in the 60-second
// Short
// -----------------------------------------------
class ProductOfNumbers {
public:
  // products since the last zero
  vector<int> p = {1};
  void add(int num) {
    // a zero wipes out every product
    if (num == 0) p = {1};
    else p.push_back(p.back() * num);
  }
  int getProduct(int k) {
    int n = p.size();
    // k reaches past a zero
    if (k >= n) return 0;
    return p[n - 1] / p[n - 1 - k];
  }
};
