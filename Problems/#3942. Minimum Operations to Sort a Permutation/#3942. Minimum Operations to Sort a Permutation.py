# ===================================================================
# 3942. Minimum Operations to Sort a Permutation
# Difficulty: Medium
# Tags: Array, Math, Breadth-First Search
# URL:
# https://leetcode.com/problems/minimum-operations-to-sort-a-permutation/
# 3 approaches, brute force -> optimal. Each block below is a
# complete class Solution: paste ONE of them into LeetCode.
# ===================================================================

# -------------------------------------------------------------------
# Approach 1 of 3: BFS Over Whole Arrays
# Time: O(n²) Space: O(n²)
# -------------------------------------------------------------------
class Solution:
    def minOperations(self, nums: List[int]) -> int:
        start = tuple(nums)
        target = tuple(range(len(nums)))
        # breadth-first over whole arrays
        dist = {start: 0}
        queue = deque([start])
        while queue:
            a = queue.popleft()
            if a == target:
                return dist[a]
            # reverse it, or rotate it left by one
            for b in (a[::-1], a[1:] + a[:1]):
                if b not in dist:
                    dist[b] = dist[a] + 1
                    queue.append(b)
        # no reachable array is sorted
        return -1

# -------------------------------------------------------------------
# Approach 2 of 3: BFS Over Two-Number States
# Time: O(n) Space: O(n)
# -------------------------------------------------------------------
class Solution:
    def minOperations(self, nums: List[int]) -> int:
        n = len(nums)
        # climbs by one, or falls by one, wrapping
        steps = {(nums[(j + 1) % n] - nums[j]) % n for j in range(n)}
        up, down = steps == {1 % n}, steps == {n - 1}
        # state: (flipped, left rotations)
        dist = [[-1] * n for _ in range(2)]
        dist[0][0] = 0
        queue = deque([(0, 0)])
        while queue:
            f, s = queue.popleft()
            first = nums[n - 1 - s] if f else nums[s]
            # sorted: it starts at 0 and climbs
            if first == 0 and (down if f else up):
                return dist[f][s]
            # reverse, or rotate left by one
            for g, t in ((1 - f, (n - s) % n), (f, (s + 1) % n)):
                if dist[g][t] < 0:
                    dist[g][t] = dist[f][s] + 1
                    queue.append((g, t))
        return -1

# -------------------------------------------------------------------
# Approach 3 of 3: Count by Case (optimal)
# Time: O(n) Space: O(1)
# -------------------------------------------------------------------
class Solution:
    def minOperations(self, nums: List[int]) -> int:
        n = len(nums)
        i = nums.index(0)
        # climbs by one, or falls by one, wrapping
        steps = {(nums[(j + 1) % n] - nums[j]) % n for j in range(n)}
        options = []
        # rotate i times, or reverse, rotate, reverse
        if steps == {1 % n}:
            options += [i, (n - i) % n + 2]
        # reverse then rotate, or rotate then reverse
        if steps == {n - 1}:
            options += [n - i, (i + 1) % n + 1]
        return min(options, default=-1)
