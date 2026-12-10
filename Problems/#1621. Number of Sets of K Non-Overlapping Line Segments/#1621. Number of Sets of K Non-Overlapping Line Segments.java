class Solution {
    private static final long MOD = 1_000_000_007L;

    public int numberOfSets(int n, int k) {
        // Every valid set of k segments is one choice of 2k values, so the
        // whole answer is the single binomial C(n + k - 1, 2k).
        long numerator = 1, denominator = 1;
        for (int i = 0; i < 2 * k; i++) {
            numerator = numerator * (n + k - 1 - i) % MOD;  // falling factorial
            denominator = denominator * (i + 1) % MOD;      // (2k)!
        }
        // MOD is prime, so dividing is multiplying by the modular inverse.
        return (int) (numerator * power(denominator, MOD - 2) % MOD);
    }

    private long power(long base, long exp) {
        long result = 1;
        base %= MOD;
        while (exp > 0) {
            if ((exp & 1) == 1) result = result * base % MOD;
            base = base * base % MOD;
            exp >>= 1;
        }
        return result;
    }
}
