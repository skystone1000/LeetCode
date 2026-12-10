// ============================================================
// 3871. Count Commas in Range II
// Difficulty : Medium
// Tags       : Math
// URL        : https://leetcode.com/problems/count-commas-in-range-ii/
// ============================================================
class Solution {
public:
    long long countCommas(long long n) {
        // Do not ask how many commas each NUMBER has. Ask how many numbers
        // each COMMA POSITION covers. The k-th comma from the right exists
        // in exactly the values >= 1000^k, and [1, n] holds n - 1000^k + 1
        // of those. Summing over k counts every comma exactly once.
        //
        // n reaches 10^15, so: (a) the loop runs at most five times, and
        // (b) the answer nears 4e15 - every variable must be 64-bit.
        // p tops out at 10^18 before the guard fails, which still fits.
        long long total = 0;
        for (long long p = 1000; p <= n; p *= 1000)
            total += n - p + 1;
        return total;
    }
};
