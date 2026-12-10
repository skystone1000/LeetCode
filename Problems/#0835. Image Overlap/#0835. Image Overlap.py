class Solution:
    def largestOverlap(self, img1: List[List[int]], img2: List[List[int]]) -> int:
        n = len(img1)

        # Where the ones are. Everything else in the grid is irrelevant.
        a = [(r, c) for r in range(n) for c in range(n) if img1[r][c]]
        b = [(r, c) for r in range(n) for c in range(n) if img2[r][c]]

        # Every pair of ones agrees on exactly one shift, so a pair is a vote
        # for that shift. The shift with the most votes is the best overlap.
        votes = Counter((br - ar, bc - ac) for ar, ac in a for br, bc in b)

        return max(votes.values(), default=0)
