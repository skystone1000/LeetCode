// ============================================================
// 836. Rectangle Overlap
// Difficulty : Easy
// Tags       : Math, Geometry
// URL        : https://leetcode.com/problems/rectangle-overlap/
// ============================================================
class Solution {
    public boolean isRectangleOverlap(int[] rec1, int[] rec2) {
        // A 2-D overlap is two 1-D overlaps, one per axis, checked separately.
        // Ranges [p, q] and [r, s] share positive length when p < s and r < q.
        boolean xOverlap = rec1[0] < rec2[2] && rec2[0] < rec1[2];
        boolean yOverlap = rec1[1] < rec2[3] && rec2[1] < rec1[3];

        // Strict on purpose: equality is a shared edge, and an edge has no area.
        return xOverlap && yOverlap;
    }
}
