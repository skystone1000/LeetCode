class Solution {
public:
    int countCommas(int n) {
        // Do not ask how many commas each NUMBER has. Ask how many numbers
        // each COMMA POSITION covers. The k-th comma from the right exists
        // in exactly the values >= 1000^k, and [1, n] holds n - 1000^k + 1
        // of those. Summing over k counts every comma exactly once.
        long long total = 0;
        for (long long power = 1000; power <= n; power *= 1000)
            total += n - power + 1;
        return (int)total;
    }
};
