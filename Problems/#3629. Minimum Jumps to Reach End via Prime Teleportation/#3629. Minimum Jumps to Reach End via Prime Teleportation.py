# ============================================================
# 3629. Minimum Jumps to Reach End via Prime Teleportation
# Difficulty : Medium
# Tags       : Array, BFS, Math, Number Theory, Sieve of Eratosthenes
# URL        : https://leetcode.com/problems/minimum-jumps-to-reach-end-via-prime-teleportation/
# ============================================================
from collections import defaultdict, deque
from math import isqrt

class Solution:
    def minJumps(self, nums: list[int]) -> int:
        n = len(nums)
        if n == 1:
            return 0

        # Step 1: Build map from each prime factor -> list of indices
        prime_to_indices = defaultdict(list)
        for i, v in enumerate(nums):
            # Find all prime factors of nums[i]
            x = v
            d = 2
            while d * d <= x:
                if x % d == 0:
                    prime_to_indices[d].append(i)
                    while x % d == 0:
                        x //= d
                d += 1
            if x > 1:  # remaining prime factor
                prime_to_indices[x].append(i)

        # Step 2: BFS
        visited = [False] * n
        visited[0] = True
        queue = deque([0])
        jumps = 0

        while queue:
            jumps += 1
            for _ in range(len(queue)):
                i = queue.popleft()

                # Adjacent steps
                for ni in [i - 1, i + 1]:
                    if 0 <= ni < n and not visited[ni]:
                        if ni == n - 1:
                            return jumps
                        visited[ni] = True
                        queue.append(ni)

                # Prime teleportation: find prime factors of nums[i]
                x = nums[i]
                d = 2
                primes_seen = set()
                while d * d <= x:
                    if x % d == 0:
                        primes_seen.add(d)
                        while x % d == 0:
                            x //= d
                    d += 1
                if x > 1:
                    primes_seen.add(x)

                for p in primes_seen:
                    if p in prime_to_indices:
                        for j in prime_to_indices[p]:
                            if not visited[j]:
                                if j == n - 1:
                                    return jumps
                                visited[j] = True
                                queue.append(j)
                        # Clear to avoid re-processing
                        del prime_to_indices[p]

        return -1  # unreachable (problem guarantees a solution)
