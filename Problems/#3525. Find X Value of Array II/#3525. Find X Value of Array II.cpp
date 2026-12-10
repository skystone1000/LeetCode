// ============================================================
// 3525. Find X Value of Array II
// Difficulty : Hard
// Tags       : Array, Math, Segment Tree
// URL        : https://leetcode.com/problems/find-x-value-of-array-ii/
// ============================================================
class Solution {
    // One node summarises one segment of the array:
    //   p     the product of the whole segment, mod k
    //   c[x]  how many of its NON-EMPTY PREFIXES leave remainder x
    struct Node { int p = 1; vector<int> c; };
    int n, K;
    vector<Node> t;

    // A prefix of [l..r] is either a prefix of the left half, or the whole
    // left half followed by a prefix of the right half. That second case is
    // why the right child's tally shifts by the left child's product.
    Node merge(const Node& a, const Node& b) {
        Node r;
        r.c.assign(K, 0);
        r.p = a.p * b.p % K;
        for (int x = 0; x < K; ++x) r.c[x] = a.c[x];
        for (int x = 0; x < K; ++x)
            if (b.c[x]) r.c[a.p * x % K] += b.c[x];
        return r;
    }
    void leaf(int i, int v) {
        t[i].c.assign(K, 0);
        t[i].p = v % K;
        t[i].c[t[i].p] = 1;
    }
    void build(int i, int l, int r, vector<int>& nums) {
        if (l == r) { leaf(i, nums[l]); return; }
        int m = (l + r) / 2;
        build(2 * i, l, m, nums);
        build(2 * i + 1, m + 1, r, nums);
        t[i] = merge(t[2 * i], t[2 * i + 1]);
    }
    void update(int i, int l, int r, int pos, int val) {
        if (l == r) { leaf(i, val); return; }
        int m = (l + r) / 2;
        if (pos <= m) update(2 * i, l, m, pos, val);
        else update(2 * i + 1, m + 1, r, pos, val);
        t[i] = merge(t[2 * i], t[2 * i + 1]);
    }
    // Fold [qs..n-1] LEFT TO RIGHT — the merge is associative but NOT
    // commutative, so the order the pieces combine in is the answer.
    Node query(int i, int l, int r, int qs) {
        if (l >= qs) return t[i];
        int m = (l + r) / 2;
        if (qs > m) return query(2 * i + 1, m + 1, r, qs);
        return merge(query(2 * i, l, m, qs), t[2 * i + 1]);
    }

public:
    vector<int> resultArray(vector<int>& nums, int k, vector<vector<int>>& queries) {
        n = nums.size();
        K = k;
        t.assign(4 * n, Node());
        build(1, 0, n - 1, nums);
        vector<int> res;
        res.reserve(queries.size());
        for (auto& q : queries) {
            update(1, 0, n - 1, q[0], q[1]);
            res.push_back(query(1, 0, n - 1, q[2]).c[q[3]]);
        }
        return res;
    }
};
