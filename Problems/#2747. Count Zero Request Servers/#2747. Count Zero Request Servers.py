# =================================================================================================
# 2747. Count Zero Request Servers
# Difficulty: Medium
# Tags: Array, Hash Table, Sliding Window, Sorting
# URL: https://leetcode.com/problems/count-zero-request-servers/
# 2 approaches, brute force -> optimal. Each block below is a complete class Solution: paste ONE of
# them into LeetCode.
# =================================================================================================

# -------------------------------------------------------------------------------------------------
# Approach 1 of 2: Scan Every Log
# Time: O(Q · (n + L)) Space: O(n)
# -------------------------------------------------------------------------------------------------
class Solution:
    def countServers(self, n: int, logs: list[list[int]], x: int, queries: list[int]) -> list[int]:
        ans = []
        for q in queries:
            # servers with a request from q - x to q
            busy = set()
            for server, time in logs:
                if q - x <= time <= q:
                    busy.add(server)
            # everyone else got nothing
            ans.append(n - len(busy))
        return ans

# -------------------------------------------------------------------------------------------------
# Approach 2 of 2: Sort, Then Slide a Window (optimal)
# Time: O(L log L + Q log Q) Space: O(n + Q)
# -------------------------------------------------------------------------------------------------
class Solution:
    def countServers(self, n: int, logs: list[list[int]], x: int, queries: list[int]) -> list[int]:
        # sort the logs by time
        logs.sort(key=lambda log: log[1])
        # answer the queries from earliest to latest
        order = sorted(range(len(queries)), key=lambda i: queries[i])
        count = [0] * (n + 1)
        active = 0
        left = 0
        right = 0
        ans = [0] * len(queries)
        for i in order:
            q = queries[i]
            # add every log up to time q
            while right < len(logs) and logs[right][1] <= q:
                server = logs[right][0]
                if count[server] == 0:
                    active += 1
                count[server] += 1
                right += 1
            # drop every log before time q - x
            while left < right and logs[left][1] < q - x:
                server = logs[left][0]
                count[server] -= 1
                if count[server] == 0:
                    active -= 1
                left += 1
            # servers with no log in the window
            ans[i] = n - active
        return ans
