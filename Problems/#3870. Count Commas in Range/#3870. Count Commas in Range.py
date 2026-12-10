class Solution:
    def countCommas(self, n: int) -> int:
        # Do not ask how many commas each NUMBER has. Ask how many numbers
        # each COMMA POSITION covers. The k-th comma from the right exists
        # in exactly the values >= 1000**k, and [1, n] holds
        # n - 1000**k + 1 of those.
        total = 0
        power = 1000
        while power <= n:
            total += n - power + 1
            power *= 1000
        return total
