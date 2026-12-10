# ========================================================================
# 2097. Valid Arrangement of Pairs
# Difficulty: Hard
# Tags: Array, Depth-First Search, Graph Theory, Eulerian Circuit,
# Eulerian Path, Semi-Eulerian Graph
# URL: https://leetcode.com/problems/valid-arrangement-of-pairs/
# 2 approaches, brute force -> optimal. Each block below is a complete
# class Solution: paste ONE of them into LeetCode.
# ========================================================================

# ------------------------------------------------------------------------
# Approach 1 of 2: Backtracking
# Time: O(n!) Space: O(n)
# ------------------------------------------------------------------------
class Solution:
    def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
        self.pairs = pairs
        self.used = [False] * len(pairs)
        self.result = []
        self.extend(-1)
        return self.result

    # add pairs one by one; undo on a dead end
    def extend(self, end):
        if len(self.result) == len(self.pairs):
            return True
        for i in range(len(self.pairs)):
            if self.used[i]:
                continue
            if end != -1 and self.pairs[i][0] != end:
                continue
            self.used[i] = True
            self.result.append(self.pairs[i])
            if self.extend(self.pairs[i][1]):
                return True
            self.used[i] = False
            self.result.pop()
        return False

# ------------------------------------------------------------------------
# Approach 2 of 2: Hierholzer's Walk (optimal)
# Time: O(n) Space: O(n)
# ------------------------------------------------------------------------
from collections import defaultdict


class Solution:
    def validArrangement(self, pairs: list[list[int]]) -> list[list[int]]:
        # each pair is an arrow from start to end
        out_edges = defaultdict(list)
        balance = defaultdict(int)
        for a, b in pairs:
            out_edges[a].append(b)
            balance[a] += 1
            balance[b] -= 1

        # start where out is one more than in
        start = pairs[0][0]
        for node in balance:
            if balance[node] == 1:
                start = node
                break

        # follow unused arrows; a stuck node joins the path
        stack = [start]
        path = []
        while stack:
            node = stack[-1]
            if out_edges[node]:
                stack.append(out_edges[node].pop())
            else:
                path.append(stack.pop())
        path.reverse()

        # neighbours on the path form the pairs
        result = []
        for i in range(len(path) - 1):
            result.append([path[i], path[i + 1]])
        return result
