class Solution:
    def numberOfSets(self, n: int, k: int) -> int:
        MOD = 10**9 + 7
        # Sliding every segment endpoint into its own slot turns the whole
        # count into one binomial: C(n + k - 1, 2k).
        numerator = denominator = 1
        for i in range(2 * k):
            numerator = numerator * (n + k - 1 - i) % MOD  # falling factorial
            denominator = denominator * (i + 1) % MOD      # (2k)!
        # MOD is prime, so Fermat's little theorem inverts the denominator.
        return numerator * pow(denominator, MOD - 2, MOD) % MOD
