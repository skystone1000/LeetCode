# =====================================================================================
# 1606. Find Servers That Handled Most Number of Requests
# Difficulty: Hard
# Tags: Array, Heap (Priority Queue), Simulation, Ordered Set
# URL: https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution:
# paste ONE of them into LeetCode.
# =====================================================================================

# -------------------------------------------------------------------------------------
# Approach 1 of 2: Scan from i % k
# Time: O(n · k) Space: O(k)
# -------------------------------------------------------------------------------------
class Solution:
    def busiestServers(self, k: int, arrival: list[int], load: list[int]) -> list[int]:
        # the time each server is free again
        free_at = [0] * k
        handled = [0] * k
        for i in range(len(arrival)):
            # try i % k first, then the next ones
            for step in range(k):
                server = (i + step) % k
                if free_at[server] <= arrival[i]:
                    free_at[server] = arrival[i] + load[i]
                    handled[server] += 1
                    break
        # every server tied for the most
        most = max(handled)
        busiest = []
        for server in range(k):
            if handled[server] == most:
                busiest.append(server)
        return busiest

# -------------------------------------------------------------------------------------
# Approach 2 of 2: Ordered Set + Heap (optimal)
# Time: O(n log k) Space: O(k)
# -------------------------------------------------------------------------------------
import heapq
from sortedcontainers import SortedList


class Solution:
    def busiestServers(self, k: int, arrival: list[int], load: list[int]) -> list[int]:
        # free servers, kept sorted by id
        free = SortedList(range(k))
        # busy servers by (end time, id)
        busy = []
        handled = [0] * k
        for i in range(len(arrival)):
            now = arrival[i]
            # release every server done by now
            while busy and busy[0][0] <= now:
                end, server = heapq.heappop(busy)
                free.add(server)
            # all busy: drop the request
            if len(free) == 0:
                continue
            # first free id at or after i % k
            pos = free.bisect_left(i % k)
            # none after it: wrap to the smallest
            if pos == len(free):
                pos = 0
            server = free.pop(pos)
            handled[server] += 1
            heapq.heappush(busy, (now + load[i], server))
        # every server tied for the most
        most = max(handled)
        busiest = []
        for server in range(k):
            if handled[server] == most:
                busiest.append(server)
        return busiest
