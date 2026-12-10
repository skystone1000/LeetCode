// ===========================================================================
// 1357. Apply Discount Every n Orders
// Difficulty: Medium
// Tags: Array, Hash Table, Design
// URL: https://leetcode.com/problems/apply-discount-every-n-orders/
// 2 approaches, brute force -> optimal. Each block below is a complete class
// Solution: paste ONE of them into LeetCode.
// ===========================================================================

// ---------------------------------------------------------------------------
// Approach 1 of 2: Search the Price List
// Time: O(m·P) per bill Space: O(P)
// ---------------------------------------------------------------------------
class Cashier {
public:
    int n;
    int discount;
    int count = 0;
    vector<int> products;
    vector<int> prices;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->products = products;
        this->prices = prices;
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        double bill = 0;
        for (int j = 0; j < product.size(); j++) {
            // search the list for this product's price
            for (int i = 0; i < products.size(); i++) {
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
};

// ---------------------------------------------------------------------------
// Approach 2 of 2: Hash Map and Counter (optimal)
// Time: O(m) per bill Space: O(P)
// ---------------------------------------------------------------------------
class Cashier {
public:
    int n;
    int discount;
    int count = 0;
    // each product id maps to its price
    unordered_map<int, int> price;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        for (int i = 0; i < products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        double bill = 0;
        for (int j = 0; j < product.size(); j++) {
            bill += amount[j] * price[product[j]];
        }
        // every n-th customer gets the discount
        if (count % n == 0) {
            bill = bill * (100 - discount) / 100;
        }
        return bill;
    }
};

// ---------------------------------------------------------------------------
// Compact: the version shown in the 60-second Short
// ---------------------------------------------------------------------------
class Cashier {
public:
  int n, d, cnt = 0;
  // product id to price
  unordered_map<int, int> price;
  Cashier(int n, int disc, vector<int>& ids, vector<int>& pr) {
    this->n = n;
    d = disc;
    for (int i = 0; i < ids.size(); i++) price[ids[i]] = pr[i];
  }
  double getBill(vector<int> p, vector<int> a) {
    cnt++;
    double bill = 0;
    for (int j = 0; j < p.size(); j++) bill += a[j] * price[p[j]];
    // every n-th customer pays less
    if (cnt % n == 0) bill = bill * (100 - d) / 100;
    return bill;
  }
};
