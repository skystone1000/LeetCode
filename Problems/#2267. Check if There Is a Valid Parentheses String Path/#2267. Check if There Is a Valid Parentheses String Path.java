// ============================================================
// 2267. Check if There Is a Valid Parentheses String Path
// Difficulty : Hard
// Tags       : Array, Dynamic Programming, Matrix, Bracket Sequences
// URL        : https://leetcode.com/problems/check-if-there-is-a-valid-parentheses-string-path/
// ============================================================
import java.math.BigInteger;

class Solution {
    public boolean hasValidPath(char[][] grid) {
        int m = grid.length, n = grid[0].length;
        // A path visits m + n - 1 cells. An odd count never balances.
        if ((m + n) % 2 == 0) return false;

        // bit k at a cell = some path reaches it with balance k.
        BigInteger[] up = new BigInteger[n], cur = new BigInteger[n];
        java.util.Arrays.fill(up, BigInteger.ZERO);
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) {
                BigInteger in = (r == 0 && c == 0)
                        ? BigInteger.ONE            // start cell: balance 0
                        : BigInteger.ZERO;
                if (r > 0) in = in.or(up[c]);       // came down from above
                if (c > 0) in = in.or(cur[c - 1]);  // came right from the left
                // '(' lifts every balance, ')' drops it and zero falls off
                cur[c] = grid[r][c] == '('
                        ? in.shiftLeft(1)
                        : in.shiftRight(1);
            }
            BigInteger[] t = up; up = cur; cur = t;
        }
        return up[n - 1].testBit(0);                // balance 0 at the corner
    }
}
