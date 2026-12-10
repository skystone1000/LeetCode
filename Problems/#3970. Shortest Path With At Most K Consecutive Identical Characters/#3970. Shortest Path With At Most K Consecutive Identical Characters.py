# =====================================================================================
# 3970. Shortest Path With At Most K Consecutive Identical Characters
# Difficulty: Medium
# Tags: String, Graph Theory, Heap (Priority Queue), Shortest Path
# URL:
# https://leetcode.com/problems/shortest-path-with-at-most-k-consecutive-identical-characters/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
# paste ONE of them into LeetCode.
# =====================================================================================

# -------------------------------------------------------------------------------------
# Approach 1 of 2: Try Every Walk
# Time: O((n·k)!) Space: O(n·k + E)
# -------------------------------------------------------------------------------------
class Solution:
    def shortestPath(self, n: int, edges: list[list[int]], labels: str, k: int) -> int:
        # graph[u]: pairs of (next node, edge weight)
        self.graph = [[] for _ in range(n)]
        for u, v, w in edges:
            self.graph[u].append((v, w))
        self.n = n
        self.labels = labels
        self.k = k
        # on_walk[node][run]: is this state already on the walk?
        self.on_walk = [[False] * (k + 1) for _ in range(n)]
        self.best = -1
        self.walk(0, 1, 0)
        return self.best

    def walk(self, node: int, run: int, cost: int) -> None:
        # this walk already costs more than the best answer
        if self.best != -1 and cost >= self.best:
            return
        if node == self.n - 1:
            self.best = cost
            return
        self.on_walk[node][run] = True
        for nxt, w in self.graph[node]:
            if self.labels[nxt] == self.labels[node]:
                new_run = run + 1
            else:
                new_run = 1
            # too many identical labels in a row
            if new_run > self.k:
                continue
            if not self.on_walk[nxt][new_run]:
                self.walk(nxt, new_run, cost + w)
        self.on_walk[node][run] = False

# -------------------------------------------------------------------------------------
# Approach 2 of 2: Dijkstra Over Run States (optimal)
# Time: O(k·E log(k·E)) Space: O(n·k + k·E)
# -------------------------------------------------------------------------------------
import heapq


class Solution:
    def shortestPath(self, n: int, edges: list[list[int]], labels: str, k: int) -> int:
        # graph[u]: pairs of (next node, edge weight)
        graph = [[] for _ in range(n)]
        for u, v, w in edges:
            graph[u].append((v, w))
        # best[node][run]: cheapest cost to stand on node
        # with its label repeated run times in a row
        best = [[float("inf")] * (k + 1) for _ in range(n)]
        best[0][1] = 0
        # heap entries: (cost, node, run), cheapest first
        heap = [(0, 0, 1)]
        while heap:
            cost, node, run = heapq.heappop(heap)
            # a cheaper visit of this state came first
            if cost > best[node][run]:
                continue
            if node == n - 1:
                return cost
            for nxt, w in graph[node]:
                if labels[nxt] == labels[node]:
                    new_run = run + 1
                else:
                    new_run = 1
                # too many identical labels in a row
                if new_run > k:
                    continue
                new_cost = cost + w
                if new_cost < best[nxt][new_run]:
                    best[nxt][new_run] = new_cost
                    heapq.heappush(heap, (new_cost, nxt, new_run))
        return -1
