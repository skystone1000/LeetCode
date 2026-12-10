# ===========================================================================
# 1882. Process Tasks Using Servers
# Difficulty: Medium
# Tags: Array, Heap (Priority Queue)
# URL: https://leetcode.com/problems/process-tasks-using-servers/
# 2 approaches, brute force -> optimal. Each block below is a complete class
# Solution: paste ONE of them into LeetCode.
# ===========================================================================

# ---------------------------------------------------------------------------
# Approach 1 of 2: Scan Every Server
# Time: O(m · n) Space: O(n)
# ---------------------------------------------------------------------------
class Solution:
    def assignTasks(self, servers: list[int], tasks: list[int]) -> list[int]:
        n = len(servers)
        # the second each server is free again
        free_at = [0] * n
        ans = []
        time = 0
        for j in range(len(tasks)):
            # task j arrives at second j
            time = max(time, j)
            # nobody free: wait for the first release
            time = max(time, min(free_at))
            # lightest free server, lowest index on a tie
            best = -1
            for i in range(n):
                if free_at[i] > time:
                    continue
                if best == -1 or servers[i] < servers[best]:
                    best = i
            ans.append(best)
            free_at[best] = time + tasks[j]
        return ans

# ---------------------------------------------------------------------------
# Approach 2 of 2: Two Heaps (optimal)
# Time: O((n + m) log n) Space: O(n)
# ---------------------------------------------------------------------------
import heapq


class Solution:
    def assignTasks(self, servers: list[int], tasks: list[int]) -> list[int]:
        # free servers by (weight, index)
        free_servers = []
        for i in range(len(servers)):
            heapq.heappush(free_servers, (servers[i], i))
        # busy servers by (free time, index)
        busy_servers = []
        ans = []
        time = 0
        for j in range(len(tasks)):
            # task j arrives at second j
            time = max(time, j)
            # nobody free: jump to the next release
            if len(free_servers) == 0:
                time = max(time, busy_servers[0][0])
            # release every server done by now
            while busy_servers and busy_servers[0][0] <= time:
                free_time, i = heapq.heappop(busy_servers)
                heapq.heappush(free_servers, (servers[i], i))
            # the lightest free server takes task j
            weight, i = heapq.heappop(free_servers)
            ans.append(i)
            heapq.heappush(busy_servers, (time + tasks[j], i))
        return ans
