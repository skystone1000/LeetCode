// ====================================================================
// 1357. Apply Discount Every n Orders
// Difficulty: Medium
// Tags: Array, Hash Table, Design
// URL: https://leetcode.com/problems/apply-discount-every-n-orders/
// 2 approaches, brute force -> optimal. Each block below is a complete
// class Solution: paste ONE of them into LeetCode.
// ====================================================================

// --------------------------------------------------------------------
// Approach 1 of 2: Search the Price List
// Time: O(m·P) per bill Space: O(P)
// --------------------------------------------------------------------
class Cashier {
    private int n;
    private int discount;
    private int count = 0;
    private int[] products;
    private int[] prices;

    public Cashier(int n, int discount, int[] products, int[] prices) {
        this.n = n;
        this.discount = discount;
        this.products = products;
        this.prices = prices;
    }

    public double getBill(int[] product, int[] amount) {
        count++;
        double bill = 0;
        for (int j = 0; j < product.length; j++) {
            // search the list for this product's price
            for (int i = 0; i < products.length; i++) {
                if (products[i] == product[j]) {
                    bill += amount[j] * prices[i];
                }
            }
        }
        // every n-th customer gets the discount
        if (count % n == 0) {
            bill = bill * (100 - discount) / 100;
        }
        return bill;
    }
}

// --------------------------------------------------------------------
// Approach 2 of 2: Hash Map and Counter (optimal)
// Time: O(m) per bill Space: O(P)
// --------------------------------------------------------------------
class Cashier {
    private int n;
    private int discount;
    private int count = 0;
    // each product id maps to its price
    private Map<Integer, Integer> price = new HashMap<>();

    public Cashier(int n, int discount, int[] products, int[] prices) {
        this.n = n;
        this.discount = discount;
        for (int i = 0; i < products.length; i++) {
            price.put(products[i], prices[i]);
        }
    }

    public double getBill(int[] product, int[] amount) {
        count++;
        double bill = 0;
        for (int j = 0; j < product.length; j++) {
            bill += amount[j] * price.get(product[j]);
        }
        // every n-th customer gets the discount
        if (count % n == 0) {
            bill = bill * (100 - discount) / 100;
        }
        return bill;
    }
}
