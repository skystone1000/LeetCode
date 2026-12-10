# ===========================================================================
# 1202. Smallest String With Swaps
# Difficulty: Medium
# Tags: Array, Hash Table, String, Depth-First Search, Breadth-First Search,
# Union-Find, Sorting
# URL: https://leetcode.com/problems/smallest-string-with-swaps/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ===========================================================================

# ---------------------------------------------------------------------------
# Approach 1 of 2: DFS Components
# Time: O(n log n + m) Space: O(n + m)
# ---------------------------------------------------------------------------
class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        n = len(s)
        graph = [[] for _ in range(n)]
        for a, b in pairs:
            graph[a].append(b)
            graph[b].append(a)

        seen = [False] * n
        result = list(s)
        for start in range(n):
            if seen[start]:
                continue
            # collect every index linked to start
            seen[start] = True
            stack = [start]
            group = []
            while stack:
                i = stack.pop()
                group.append(i)
                for j in graph[i]:
                    if not seen[j]:
                        seen[j] = True
                        stack.append(j)
            # smallest letters go to smallest indices
            group.sort()
            letters = [s[i] for i in group]
            letters.sort()
            for k in range(len(group)):
                result[group[k]] = letters[k]
        return "".join(result)

# ---------------------------------------------------------------------------
# Approach 2 of 2: Union-Find (optimal)
# Time: O((n + m) log n) Space: O(n)
# ---------------------------------------------------------------------------
class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        n = len(s)
        parent = list(range(n))

        # follow parents up to the group's leader
        def find(x):
            while parent[x] != x:
                # point x at its grandparent
                parent[x] = parent[parent[x]]
                x = parent[x]
            return x

        # join the groups of every pair
        for a, b in pairs:
            parent[find(b)] = find(a)

        # collect each group's letters
        letters = {}
        for i in range(n):
            leader = find(i)
            if leader not in letters:
                letters[leader] = []
            letters[leader].append(s[i])
        for leader in letters:
            letters[leader].sort()

        # each group hands out its letters in order
        used = [0] * n
        result = []
        for i in range(n):
            leader = find(i)
            result.append(letters[leader][used[leader]])
            used[leader] += 1
        return "".join(result)
