# ============================================================
# 836. Rectangle Overlap
# Difficulty : Easy
# Tags       : Math, Geometry
# URL        : https://leetcode.com/problems/rectangle-overlap/
# ============================================================
class Solution:
    def isRectangleOverlap(self, rec1: List[int], rec2: List[int]) -> bool:
        x1, y1, x2, y2 = rec1
        a1, b1, a2, b2 = rec2

        # A 2-D overlap is two 1-D overlaps, one per axis, checked separately.
        # Ranges [p, q] and [r, s] share positive length when p < s and r < q.
        x_overlap = x1 < a2 and a1 < x2
        y_overlap = y1 < b2 and b1 < y2

        # Strict on purpose: equality is a shared edge, and an edge has no area.
        return x_overlap and y_overlap
