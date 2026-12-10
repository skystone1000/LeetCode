class Solution {
public:
    int largestOverlap(vector<vector<int>>& img1, vector<vector<int>>& img2) {
        int n = img1.size(), best = 0;

        // Where the ones are. Everything else in the grid is irrelevant.
        vector<pair<int, int>> a, b;
        for (int r = 0; r < n; ++r)
            for (int c = 0; c < n; ++c) {
                if (img1[r][c]) a.push_back({r, c});
                if (img2[r][c]) b.push_back({r, c});
            }

        // One tally slot per shift. Offsets run from -(n-1) to n-1, so add n
        // to index them from zero.
        vector<vector<int>> votes(2 * n, vector<int>(2 * n, 0));

        // Every pair of ones agrees on exactly one shift. Let it vote.
        for (auto [ar, ac] : a)
            for (auto [br, bc] : b)
                best = max(best, ++votes[br - ar + n][bc - ac + n]);

        return best;
    }
};
