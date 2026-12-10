# ===========================================================================================================
# 2076. Process Restricted Friend Requests
# Difficulty: Hard
# Tags: Union-Find, Graph Theory
# URL: https://leetcode.com/problems/process-restricted-friend-requests/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE of them into
# LeetCode.
# ===========================================================================================================

# -----------------------------------------------------------------------------------------------------------
# Approach 1 of 2: Search Both Groups
# Time: O(q·(n + q + r)) Space: O(n + q)
# -----------------------------------------------------------------------------------------------------------
class Solution:
    def friendRequests(self, n: int, restrictions: list[list[int]], requests: list[list[int]]) -> list[bool]:
        friends = [[] for _ in range(n)]

        # mark everyone reachable from start
        def group(start):
            seen = [False] * n
            seen[start] = True
            stack = [start]
            while stack:
                person = stack.pop()
                for other in friends[person]:
                    if not seen[other]:
                        seen[other] = True
                        stack.append(other)
            return seen

        result = []
        for u, v in requests:
            in_u = group(u)
            in_v = group(v)
            ok = True
            for x, y in restrictions:
                # x and y would end up in one group
                if (in_u[x] and in_v[y]) or (in_u[y] and in_v[x]):
                    ok = False
                    break
            if ok:
                friends[u].append(v)
                friends[v].append(u)
            result.append(ok)
        return result

# -----------------------------------------------------------------------------------------------------------
# Approach 2 of 2: Union-Find (optimal)
# Time: O(q·r·log n) Space: O(n)
# -----------------------------------------------------------------------------------------------------------
class Solution:
    def friendRequests(self, n: int, restrictions: list[list[int]], requests: list[list[int]]) -> list[bool]:
        parent = list(range(n))

        # follow parents up to the group's leader
        def find(x):
            while parent[x] != x:
                # point x at its grandparent
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        result = []
        for u, v in requests:
            a = find(u)
            b = find(v)
            ok = True
            for x, y in restrictions:
                rx = find(x)
                ry = find(y)
                # this pair would join the two groups
                if (rx == a and ry == b) or (rx == b and ry == a):
                    ok = False
                    break
            if ok:
                parent[b] = a
            result.append(ok)
        return result
