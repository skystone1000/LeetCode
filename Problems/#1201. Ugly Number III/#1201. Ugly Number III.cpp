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
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        int count = 0;
        long long x = 0;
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
};

// -------------------------------------------------------
// Approach 2 of 2: Binary Search + Inclusion-Exclusion
// (optimal)
// Time: O(log M) Space: O(1)
// -------------------------------------------------------
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        // numbers two or three of them divide
        long long ab = lcm(a, b);
        long long ac = lcm(a, c);
        long long bc = lcm(b, c);
        long long abc = lcm(ab, c);
        long long lo = 1;
        long long hi = 2000000000;
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            // ugly numbers from 1 to mid
            long long count = mid / a + mid / b + mid / c;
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

    long long lcm(long long x, long long y) {
        return x / gcd(x, y) * y;
    }

    long long gcd(long long x, long long y) {
        while (y != 0) {
            long long rest = x % y;
            x = y;
            y = rest;
        }
        return x;
    }
};

// -------------------------------------------------------
// Compact: the version shown in the 60-second Short
// -------------------------------------------------------
class Solution {
public:
  int nthUglyNumber(int n, int a, int b, int c) {
    long long ab = lcm(a, b), ac = lcm(a, c);
    long long bc = lcm(b, c), abc = lcm(ab, c);
    long long lo = 1, hi = 2000000000;
    while (lo < hi) {
      long long m = (lo + hi) / 2;
      // ugly numbers from 1 to m
      long long cnt = m / a + m / b + m / c;
      cnt -= m / ab + m / ac + m / bc;
      cnt += m / abc;
      if (cnt >= n) hi = m;
      else lo = m + 1;
    }
    return lo;
  }
  long long lcm(long long x, long long y) {
    return x / gcd(x, y) * y;
  }
};
