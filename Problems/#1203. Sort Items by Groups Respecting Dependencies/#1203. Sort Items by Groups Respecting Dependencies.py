# ===================================================================================================
# 1203. Sort Items by Groups Respecting Dependencies
# Difficulty: Hard
# Tags: Depth-First Search, Breadth-First Search, Graph Theory, Topological Sort, Directed Acyclic
# Graph
# URL: https://leetcode.com/problems/sort-items-by-groups-respecting-dependencies/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE of
# them into LeetCode.
# ===================================================================================================

# ---------------------------------------------------------------------------------------------------
# Approach 1 of 2: DFS Topological Sort
# Time: O(n + m + E) Space: O(n + m + E)
# ---------------------------------------------------------------------------------------------------
import sys


class Solution:
    def sortItems(self, n: int, m: int, group: list[int], beforeItems: list[list[int]]) -> list[int]:
        sys.setrecursionlimit(100000)
        # an item with no group gets a group of its own
        for i in range(n):
            if group[i] == -1:
                group[i] = m
                m += 1

        # edges point from the item before to the item after
        item_next = [[] for _ in range(n)]
        group_next = [[] for _ in range(m)]
        for i in range(n):
            for before in beforeItems[i]:
                item_next[before].append(i)
                if group[before] != group[i]:
                    group_next[group[before]].append(group[i])

        item_order = self.dfs_sort(item_next)
        group_order = self.dfs_sort(group_next)
        # a cycle means no order exists
        if item_order is None or group_order is None:
            return []

        # items keep their sorted order inside each group
        members = [[] for _ in range(m)]
        for item in item_order:
            members[group[item]].append(item)
        result = []
        for g in group_order:
            result.extend(members[g])
        return result

    # state 0 = new, 1 = on the path, 2 = finished
    def dfs_sort(self, next_nodes):
        self.state = [0] * len(next_nodes)
        self.finished = []
        for v in range(len(next_nodes)):
            if self.state[v] == 0:
                if not self.visit(v, next_nodes):
                    return None
        # the last to finish comes first
        self.finished.reverse()
        return self.finished

    def visit(self, v, next_nodes):
        self.state[v] = 1
        for w in next_nodes[v]:
            # w is still on the path: a cycle
            if self.state[w] == 1:
                return False
            if self.state[w] == 0:
                if not self.visit(w, next_nodes):
                    return False
        self.state[v] = 2
        self.finished.append(v)
        return True

# ---------------------------------------------------------------------------------------------------
# Approach 2 of 2: Kahn's Two Sorts (optimal)
# Time: O(n + m + E) Space: O(n + m + E)
# ---------------------------------------------------------------------------------------------------
from collections import deque


class Solution:
    def sortItems(self, n: int, m: int, group: list[int], beforeItems: list[list[int]]) -> list[int]:
        # an item with no group gets a group of its own
        for i in range(n):
            if group[i] == -1:
                group[i] = m
                m += 1

        # edges point from the item before to the item after
        item_next = [[] for _ in range(n)]
        item_in = [0] * n
        group_next = [[] for _ in range(m)]
        group_in = [0] * m
        for i in range(n):
            for before in beforeItems[i]:
                item_next[before].append(i)
                item_in[i] += 1
                if group[before] != group[i]:
                    group_next[group[before]].append(group[i])
                    group_in[group[i]] += 1

        item_order = self.kahn_sort(item_next, item_in)
        group_order = self.kahn_sort(group_next, group_in)
        # a cycle leaves some node out of the order
        if len(item_order) < n or len(group_order) < m:
            return []

        # items keep their sorted order inside each group
        members = [[] for _ in range(m)]
        for item in item_order:
            members[group[item]].append(item)
        result = []
        for g in group_order:
            result.extend(members[g])
        return result

    # take nodes once nothing is left before them
    def kahn_sort(self, next_nodes, in_count):
        queue = deque()
        for v in range(len(in_count)):
            if in_count[v] == 0:
                queue.append(v)
        order = []
        while queue:
            v = queue.popleft()
            order.append(v)
            for w in next_nodes[v]:
                in_count[w] -= 1
                if in_count[w] == 0:
                    queue.append(w)
        return order
