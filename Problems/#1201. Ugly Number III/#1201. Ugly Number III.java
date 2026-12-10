// =======================================================
// 1201. Ugly Number III
// Difficulty: Medium
// Tags: Math, Binary Search, Combinatorics, Number
// Theory, Least Common Multiple, Euclidean Algorithm,
// Greatest Common Divisor, Inclusion-Exclusion Principle
// URL: https://leetcode.com/problems/ugly-number-iii/
// 2 approaches, brute force -> optimal. Each block below
// is a complete class Solution: paste ONE of them into
// LeetCode.
// =======================================================

// -------------------------------------------------------
// Approach 1 of 2: Count Up One by One
// Time: O(answer) Space: O(1)
// -------------------------------------------------------
class Solution {
    public int nthUglyNumber(int n, int a, int b, int c) {
        int count = 0;
        long x = 0;
        // walk up one number at a time
        while (count < n) {
            x++;
            // ugly if a, b or c divides x
            if (x % a == 0 || x % b == 0 || x % c == 0) {
                count++;
            }
        }
        return (int) x;
    }
}

// -------------------------------------------------------
// Approach 2 of 2: Binary Search + Inclusion-Exclusion
// (optimal)
// Time: O(log M) Space: O(1)
// -------------------------------------------------------
class Solution {
    public int nthUglyNumber(int n, int a, int b, int c) {
        // numbers two or three of them divide
        long ab = lcm(a, b);
        long ac = lcm(a, c);
        long bc = lcm(b, c);
        long abc = lcm(ab, c);
        long lo = 1;
        long hi = 2000000000L;
        while (lo < hi) {
            long mid = (lo + hi) / 2;
            // ugly numbers from 1 to mid
            long count = mid / a + mid / b + mid / c;
            count -= mid / ab + mid / ac + mid / bc;
            count += mid / abc;
            if (count >= n) {
                // mid is enough, so try smaller
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return (int) lo;
    }

    private long lcm(long x, long y) {
        return x / gcd(x, y) * y;
    }

    private long gcd(long x, long y) {
        while (y != 0) {
            long rest = x % y;
            x = y;
            y = rest;
        }
        return x;
    }
}
