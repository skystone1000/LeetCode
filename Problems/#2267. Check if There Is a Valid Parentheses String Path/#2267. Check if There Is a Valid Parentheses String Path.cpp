// ============================================================
// 2267. Check if There Is a Valid Parentheses String Path
// Difficulty : Hard
// Tags       : Array, Dynamic Programming, Matrix, Bracket Sequences
// URL        : https://leetcode.com/problems/check-if-there-is-a-valid-parentheses-string-path/
// ============================================================
class Solution {
public:
    bool hasValidPath(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // A path visits m + n - 1 cells. An odd count never balances.
        if ((m + n) % 2 == 0) return false;

        // bit k at a cell = some path reaches it with balance k.
        // Balance never usefully passes (m + n) / 2, so 128 bits is ample.
        vector<bitset<128>> up(n), cur(n);
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                bitset<128> in;
                if (!r && !c) in[0] = 1;     // start cell: balance 0
                if (r) in |= up[c];          // came down from above
                if (c) in |= cur[c - 1];     // came right from the left
                // '(' lifts every balance, ')' drops it -- and a balance
                // of zero falls off the bottom, which is the negative case.
                cur[c] = grid[r][c] == '(' ? in << 1 : in >> 1;
            }
            up = cur;
        }
        return up[n - 1][0];                 // balance 0 at the far corner
    }
};
