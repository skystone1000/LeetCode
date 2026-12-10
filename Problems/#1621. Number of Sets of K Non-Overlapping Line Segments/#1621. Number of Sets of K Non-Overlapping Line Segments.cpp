class Solution {
public:
    int numberOfSets(int n, int k) {
        const long long MOD = 1e9 + 7;
        // Every layout is 2k values chosen from n + k - 1 slots.
        long long numerator = 1, denominator = 1;
        for (int i = 0; i < 2 * k; ++i) {
            numerator = numerator * (n + k - 1 - i) % MOD;
            denominator = denominator * (i + 1) % MOD;
        }
        // MOD is prime, so dividing is multiplying by the inverse.
        return numerator * power(denominator, MOD - 2, MOD) % MOD;
    }

private:
    long long power(long long base, long long exp, long long mod) {
        long long result = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) result = result * base % mod;
            base = base * base % mod;
            exp >>= 1;
        }
        return result;
    }
};
